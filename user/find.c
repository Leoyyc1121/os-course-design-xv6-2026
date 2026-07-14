#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

static char*
basename(char *path)
{
  char *name;

  name = path + strlen(path);
  while(name > path && name[-1] != '/')
    name--;
  return name;
}

static void
find(char *path, char *target)
{
  char buf[512];
  char name[DIRSIZ + 1];
  char *end;
  int fd;
  struct dirent de;
  struct stat st;

  fd = open(path, 0);
  fstat(fd, &st);

  if(st.type == T_FILE){
    if(strcmp(basename(path), target) == 0)
      printf("%s\n", path);
    close(fd);
    return;
  }

  if(st.type != T_DIR){
    close(fd);
    return;
  }


  strcpy(buf, path);
  end = buf + strlen(buf);
  *end++ = '/';

  while(read(fd, &de, sizeof(de)) == sizeof(de)){
    if(de.inum == 0)
      continue;

    memmove(name, de.name, DIRSIZ);
    name[DIRSIZ] = 0;
    if(strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
      continue;

    strcpy(end, name);
    stat(buf, &st);

    if(strcmp(name, target) == 0)
      printf("%s\n", buf);
    if(st.type == T_DIR)
      find(buf, target);
  }

  close(fd);
}

int
main(int argc, char *argv[])
{
  if(argc != 3){
    fprintf(2, "Usage: find path name\n");
    exit(1);
  }

  find(argv[1], argv[2]);
  exit(0);
}
