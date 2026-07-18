#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  // sleep 命令只需要一个参数：休眠的 tick 数。
  if(argc != 2){
    fprintf(2, "usage: sleep ticks\n");
    exit(1);
  }

  // xv6 的 sleep 系统调用以 tick 为单位，先把字符串参数转成整数。
  sleep(atoi(argv[1]));
  exit(0);
}
