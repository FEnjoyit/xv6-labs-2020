#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static void
primepipe(int left[2])
{
  int p;
  int n;
  int right[2];

  close(left[1]);
  if(read(left[0], &p, sizeof(p)) != sizeof(p)){
    close(left[0]);
    exit(0);
  }

  printf("prime %d\n", p);

  if(pipe(right) < 0){
    fprintf(2, "primes: pipe failed\n");
    exit(1);
  }

  int pid = fork();
  if(pid < 0){
    fprintf(2, "primes: fork failed\n");
    exit(1);
  }

  if(pid == 0){
    close(left[0]);
    primepipe(right);
    exit(0);
  }

  close(right[0]);
  while(read(left[0], &n, sizeof(n)) == sizeof(n)){
    if(n % p != 0)
      write(right[1], &n, sizeof(n));
  }
  close(left[0]);
  close(right[1]);
  wait(0);
  exit(0);
}

int
main(int argc, char *argv[])
{
  int p[2];

  if(argc != 1){
    fprintf(2, "usage: primes\n");
    exit(1);
  }
  if(pipe(p) < 0){
    fprintf(2, "primes: pipe failed\n");
    exit(1);
  }

  int pid = fork();
  if(pid < 0){
    fprintf(2, "primes: fork failed\n");
    exit(1);
  }

  if(pid == 0){
    primepipe(p);
    exit(0);
  }

  close(p[0]);
  for(int i = 2; i <= 35; i++)
    write(p[1], &i, sizeof(i));
  close(p[1]);
  wait(0);
  exit(0);
}
