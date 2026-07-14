#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static void
sieve(int input)
{
  int prime;
  int number;
  int next[2];

  if(read(input, &prime, sizeof(prime)) != sizeof(prime)){
    close(input);
    exit(0);
  }

  printf("prime %d\n", prime);

  pipe(next);

  if(fork() == 0){
    close(input);
    close(next[1]);
    sieve(next[0]);
  }

  close(next[0]);
  while(read(input, &number, sizeof(number)) == sizeof(number)){
    if(number % prime != 0){
      write(next[1], &number, sizeof(number));
    }
  }

  close(input);
  close(next[1]);
  wait(0);
  exit(0);
}

int
main(void)
{
  int first[2];
  int number;

  pipe(first);

  if(fork() == 0){
    close(first[1]);
    sieve(first[0]);
  }

  close(first[0]);
  for(number = 2; number <= 35; number++){
    write(first[1], &number, sizeof(number));
  }

  close(first[1]);
  wait(0);
  exit(0);
}
