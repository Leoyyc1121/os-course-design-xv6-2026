#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "user/user.h"

#define LINE_SIZE 512

static void
run_line(int argc, char *argv[], char *line)
{
  char *args[MAXARG];
  char *p;
  int count;
  int i;

  count = 0;
  for(i = 1; i < argc; i++)
    args[count++] = argv[i];

  p = line;
  while(*p){
    while(*p == ' ' || *p == '\t')
      *p++ = 0;
    if(*p == 0)
      break;

    args[count++] = p;

    while(*p && *p != ' ' && *p != '\t')
      p++;
    if(*p)
      *p++ = 0;
  }
  args[count] = 0;

  if(count == argc - 1)
    return;

  if(fork() == 0){
    exec(args[0], args);
    exit(1);
  }

  wait(0);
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

  length = 0;
  while((n = read(0, &c, 1)) == 1){
    if(c == '\n'){
      line[length] = 0;
      run_line(argc, argv, line);
      length = 0;
      continue;
    }

    line[length++] = c;
  }

  if(length > 0){
    line[length] = 0;
    run_line(argc, argv, line);
  }

  exit(0);
}
