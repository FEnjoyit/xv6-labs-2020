#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  char buf[512];
  char *xargv[MAXARG];
  char line[512];
  int n = 0;

  if(argc < 2){
    fprintf(2, "usage: xargs command [args...]\n");
    exit(1);
  }

  for(int i = 1; i < argc; i++)
    xargv[i-1] = argv[i];

  while(read(0, &buf[n], 1) == 1){
    if(buf[n] == '\n'){
      buf[n] = 0;
      strcpy(line, buf);
      xargv[argc-1] = line;
      xargv[argc] = 0;
      int pid = fork();
      if(pid < 0){
        fprintf(2, "xargs: fork failed\n");
        exit(1);
      }
      if(pid == 0){
        exec(xargv[0], xargv);
        fprintf(2, "xargs: exec %s failed\n", xargv[0]);
        exit(1);
      }
      wait(0);
      n = 0;
      continue;
    }
    n++;
    if(n >= sizeof(buf)-1){
      fprintf(2, "xargs: line too long\n");
      exit(1);
    }
  }

  if(n > 0){
    buf[n] = 0;
    strcpy(line, buf);
    xargv[argc-1] = line;
    xargv[argc] = 0;
    if(fork() == 0){
      exec(xargv[0], xargv);
      fprintf(2, "xargs: exec %s failed\n", xargv[0]);
      exit(1);
    }
    wait(0);
  }

  exit(0);
}
