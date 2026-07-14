#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  int parent_to_child[2];
  int child_to_parent[2];
  char byte = 'x';

  pipe(parent_to_child);
  pipe(child_to_parent);

  if(fork() == 0){
    close(parent_to_child[1]);
    close(child_to_parent[0]);

    read(parent_to_child[0], &byte, 1);
    printf("%d: received ping\n", getpid());
    write(child_to_parent[1], &byte, 1);

    close(parent_to_child[0]);
    close(child_to_parent[1]);
    exit(0);
  }

  close(parent_to_child[0]);
  close(child_to_parent[1]);

  write(parent_to_child[1], &byte, 1);
  read(child_to_parent[0], &byte, 1);
  printf("%d: received pong\n", getpid());

  close(parent_to_child[1]);
  close(child_to_parent[0]);
  wait(0);
  exit(0);
}
