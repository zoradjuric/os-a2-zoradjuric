#include "kernel/types.h"
#include "kernel/pinfo.h"
#include "user/user.h"

static int
mine(struct pinfo *out)
{
  struct pinfo pi[64];
  int n = getpinfo(pi, 64);
  int me = getpid();
  for (int i = 0; i < n; i++)
    if (pi[i].pid == me) {
      *out = pi[i];
      return 0;
    }
  return -1;
}

int
main(void)
{
  struct pinfo a, b;
  int fails = 0;

  if (getpinfo((struct pinfo *)0, -1) != -1) {
    printf("FAIL: max < 0 should return -1\n");
    fails++;
  }
  if (mine(&a) < 0) {
    printf("FAIL: own pid not listed\n");
    exit(1);
  }
  int t0 = uptime();
  while (uptime() - t0 < 20)
    ;
  mine(&b);
  printf("runticks %d -> %d, nsched %d -> %d, level %d\n", a.runticks,
         b.runticks, a.nsched, b.nsched, b.level);
  if (b.runticks - a.runticks < 10) {
    printf("FAIL: spinning process not charged about every tick\n");
    fails++;
  }
  int pid = fork();
  if (pid == 0) {
    struct pinfo c;
    mine(&c);
    if (c.runticks > 1 || c.level != 0) {
      printf("FAIL: child counters did not start at 0\n");
      exit(1);
    }
    exit(0);
  }
  int st;
  wait(&st);
  if (st != 0)
    fails++;
  printf(fails ? "pinfotest: FAILED\n" : "pinfotest: OK\n");
  exit(fails != 0);
}
