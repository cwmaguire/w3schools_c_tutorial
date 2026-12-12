#include <signal.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

/*
 * The signal (SIGINT == 2) will automatically wake the process up from sleep
 * and it will exit
 * 
 * sleep(3)
 * sleep()  causes  the calling thread to sleep either until the number of
 * real-time seconds specified in seconds have elapsed or until a signal
 * arrives which is not ignored.
 * 
 */

void handler(int sig, siginfo_t *info, void *ucontext){
  (void) info;
  (void) ucontext;

  printf("Caught signal %d\n", sig);
  return;
}

int main(int argc, char **argv){
  (void) argc;
  (void) argv;

  struct sigaction *sa;
  sa = (struct sigaction *) malloc(sizeof(struct sigaction));

  sa->sa_sigaction = handler;

  sigaction(2, sa, NULL);

  sleep(60);

  return 0;
}
