#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static void
primepipe(int left[2])
{
  int p;
  int n;
  int right[2];

  // 当前进程只从左侧管道读取数据，先关闭不用的写端。
  close(left[1]);
  // 管道中的第一个数就是当前阶段筛出的素数。
  if(read(left[0], &p, sizeof(p)) != sizeof(p)){
    close(left[0]);
    exit(0);
  }

  printf("prime %d\n", p);

  // 右侧管道连接到下一层筛选进程。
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
    // 子进程继续递归处理下一层管道。
    close(left[0]);
    primepipe(right);
    exit(0);
  }

  // 父进程把不能被当前素数整除的数传给下一层。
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

  // 主进程负责产生 2 到 35 的初始整数流。
  close(p[0]);
  for(int i = 2; i <= 35; i++)
    write(p[1], &i, sizeof(i));
  close(p[1]);
  wait(0);
  exit(0);
}
