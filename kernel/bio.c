// 块缓存使用哈希桶保存磁盘块，减少不同进程之间的锁竞争。

#include "types.h"
#include "param.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "riscv.h"
#include "defs.h"
#include "fs.h"
#include "buf.h"

#define NBUCKET 13

struct bucket {
  struct spinlock lock;
  struct buf head;
};

struct {
  // 缓存未命中时，用这把锁串行完成缓冲区换入。
  struct spinlock lock;
  struct bucket bucket[NBUCKET];
  struct buf buf[NBUF];
} bcache;

static uint
hash(uint blockno)
{
  return blockno % NBUCKET;
}

static void
insert(struct buf *head, struct buf *b)
{
  b->next = head->next;
  b->prev = head;
  head->next->prev = b;
  head->next = b;
}

static void
remove(struct buf *b)
{
  b->next->prev = b->prev;
  b->prev->next = b->next;
}

void
binit(void)
{
  struct buf *b;

  initlock(&bcache.lock, "bcache.evict");
  for(int i = 0; i < NBUCKET; i++){
    initlock(&bcache.bucket[i].lock, "bcache.bucket");
    bcache.bucket[i].head.prev = &bcache.bucket[i].head;
    bcache.bucket[i].head.next = &bcache.bucket[i].head;
  }

  // 新缓冲区的块号为 0，所以先放入第 0 个桶。
  for(b = bcache.buf; b < bcache.buf + NBUF; b++){
    initsleeplock(&b->lock, "buffer");
    insert(&bcache.bucket[0].head, b);
  }
}

// 查找指定磁盘块；未命中时换入一个未使用的缓冲区。
static struct buf*
bget(uint dev, uint blockno)
{
  struct buf *b;
  uint h = hash(blockno);

  acquire(&bcache.bucket[h].lock);
  for(b = bcache.bucket[h].head.next;
      b != &bcache.bucket[h].head; b = b->next){
    if(b->dev == dev && b->blockno == blockno){
      b->refcnt++;
      release(&bcache.bucket[h].lock);
      acquiresleep(&b->lock);
      return b;
    }
  }
  release(&bcache.bucket[h].lock);

  // 未命中时串行换入，避免同一磁盘块被重复缓存。
  acquire(&bcache.lock);
  acquire(&bcache.bucket[h].lock);

  // 等待换入锁期间，目标块可能已经被其他进程放入缓存。
  for(b = bcache.bucket[h].head.next;
      b != &bcache.bucket[h].head; b = b->next){
    if(b->dev == dev && b->blockno == blockno){
      b->refcnt++;
      release(&bcache.bucket[h].lock);
      release(&bcache.lock);
      acquiresleep(&b->lock);
      return b;
    }
  }

  for(b = bcache.buf; b < bcache.buf + NBUF; b++){
    uint oldh = hash(b->blockno);
    if(oldh != h)
      acquire(&bcache.bucket[oldh].lock);

    if(b->refcnt == 0){
      remove(b);
      b->dev = dev;
      b->blockno = blockno;
      b->valid = 0;
      b->refcnt = 1;
      insert(&bcache.bucket[h].head, b);

      if(oldh != h)
        release(&bcache.bucket[oldh].lock);
      release(&bcache.bucket[h].lock);
      release(&bcache.lock);
      acquiresleep(&b->lock);
      return b;
    }

    if(oldh != h)
      release(&bcache.bucket[oldh].lock);
  }

  release(&bcache.bucket[h].lock);
  release(&bcache.lock);
  panic("bget: no buffers");
}

// 返回已经加锁并包含指定磁盘块的缓冲区。
struct buf*
bread(uint dev, uint blockno)
{
  struct buf *b;

  b = bget(dev, blockno);
  if(!b->valid) {
    virtio_disk_rw(b, 0);
    b->valid = 1;
  }
  return b;
}

// 将缓冲区内容写回磁盘。
void
bwrite(struct buf *b)
{
  if(!holdingsleep(&b->lock))
    panic("bwrite");
  virtio_disk_rw(b, 1);
}

// 释放缓冲区，并减少所在哈希桶中的引用计数。
void
brelse(struct buf *b)
{
  uint h;

  if(!holdingsleep(&b->lock))
    panic("brelse");

  releasesleep(&b->lock);

  h = hash(b->blockno);
  acquire(&bcache.bucket[h].lock);
  b->refcnt--;
  release(&bcache.bucket[h].lock);
}

void
bpin(struct buf *b)
{
  uint h = hash(b->blockno);

  acquire(&bcache.bucket[h].lock);
  b->refcnt++;
  release(&bcache.bucket[h].lock);
}

void
bunpin(struct buf *b)
{
  uint h = hash(b->blockno);

  acquire(&bcache.bucket[h].lock);
  b->refcnt--;
  release(&bcache.bucket[h].lock);
}