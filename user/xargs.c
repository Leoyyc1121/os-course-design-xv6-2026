#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "user/user.h"

#define LINE_SIZE 512

static int
run_line(int argc, char *argv[], char *line)
{
  char *args[MAXARG];
  char *p;
  int count;
  int pid;
  int i;

  count = 0;
  for(i = 1; i < argc; i++){
    if(count >= MAXARG - 1){
      fprintf(2, "xargs: too many arguments\n");
      return -1;
    }
    args[count++] = argv[i];
  }

  p = line;
  while(*p){
    while(*p == ' ' || *p == '\t')
      *p++ = 0;
    if(*p == 0)
      break;

    if(count >= MAXARG - 1){
      fprintf(2, "xargs: too many arguments\n");
      return -1;
    }
    args[count++] = p;

    while(*p && *p != ' ' && *p != '\t')
      p++;
    if(*p)
      *p++ = 0;
  }
  args[count] = 0;

  if(count == argc - 1)
    return 0;

  pid = fork();
  if(pid < 0){
    fprintf(2, "xargs: fork failed\n");
    return -1;
  }
  if(pid == 0){
    exec(args[0], args);
    fprintf(2, "xargs: exec %s failed\n", args[0]);
    exit(1);
  }

  wait(0);
  return 0;
}

int
main(int argc, char *argv[])
{
  char line[LINE_SIZE];
  char c;
  int length;
  int n;

  if(argc < 2){
    fprintf(2, "Usage: xargs command [args...]\n");
    exit(1);
  }
  if(argc - 1 >= MAXARG){
    fprintf(2, "xargs: too many arguments\n");
    exit(1);
  }

  length = 0;
  while((n = read(0, &c, 1)) == 1){
    if(c == '\n'){
      line[length] = 0;
      if(run_line(argc, argv, line) < 0)
        exit(1);
      length = 0;
      continue;
    }

    if(length >= sizeof(line) - 1){
      fprintf(2, "xargs: input line too long\n");
      exit(1);
    }
    line[length++] = c;
  }

  if(n < 0){
    fprintf(2, "xargs: read failed\n");
    exit(1);
  }
  if(length > 0){
    line[length] = 0;
    if(run_line(argc, argv, line) < 0)
      exit(1);
  }

  exit(0);
}
