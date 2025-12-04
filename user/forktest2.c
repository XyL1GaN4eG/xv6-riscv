// Test that fork can create more than N processes.
// Tiny executable so that the limit can be filling the proc table.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define N  1000

void
print(const char *s)
{
  write(1, s, strlen(s));
}

void
forktest2(void)
{
  int n, pid;
  int ok = 1;

  print("fork test 2\n");

  for(n = 0; n <= N; n++){
    pid = fork();
    if(pid < 0)
      break;
    if(pid == 0)
      exit(0);
  }

  if(n == 0){
    print("fork failed at start\n");
    ok = 0;
  } else if(n <= N){
    print("fork didn't exceed N\n");
    ok = 0;
  }

  for(; n > 0; n--){
    if(wait(0) < 0){
      print("wait stopped early\n");
      exit(1);
    }
  }

  if(wait(0) != -1){
    print("wait got too many\n");
    exit(1);
  }

  if(!ok)
    exit(1);

  print("fork test 2 OK\n");
}

int
main(void)
{
  forktest2();
  exit(0);
}
