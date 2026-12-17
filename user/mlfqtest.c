#include "kernel/types.h"
#include "kernel/pinfo.h"
#include "user/user.h"

static void
dump(char *tag)
{
  struct pinfo pi[64];
  int n = getpinfo(pi, 64);
  printf("%s (n=%d)\n", tag, n);
  for (int i = 0; i < n; i++)
    printf("  pid=%d %s state=%d level=%d run=%d nsched=%d ctime=%d\n", pi[i].pid,
           pi[i].name, pi[i].state, pi[i].level, pi[i].runticks, pi[i].nsched,
           pi[i].ctime);
}

int
main(void)
{
  dump("start");
  int pid = fork();
  if (pid == 0) {
    volatile unsigned long x = 0;
    for (unsigned long i = 0; i < 400000000UL; i++)
      x += i;
    exit(0);
  }
  pause(5);
  dump("child spinning");
  pause(30);
  dump("later");
  printf("bad max=%d\n", getpinfo((struct pinfo *)0, -1));
  kill(pid);
  wait(0);
  exit(0);
}
