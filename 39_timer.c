#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <unistd.h> // sleep
#include <errno.h>
#include <string.h>

void handler(int sig, siginfo_t *info, void *ucontext){
  (void) info;
  (void) ucontext;

  printf("Caught signal %d\n", sig);
  return;
}

int main(int argc, char **argv){
  (void) argc;
  (void) argv;

  // handle the alarm signal from the timer
  struct sigaction *sa;
  sa = (struct sigaction *) malloc(sizeof(struct sigaction));
  sa->sa_sigaction = handler;
  sigaction(SIGALRM, sa, NULL);  // see bits/signal.h

  // clockid_t *clk_id;
  // clk_id = (clockid_t *) malloc(sizeof(clockid_t));

  // I think this is opaque
  timer_t *timer_id;
  timer_id = (timer_t *) malloc(sizeof(timer_t));
  *timer_id = NULL;
  //printf("timer_id: %p\n", timer_id);
  int result = timer_create(CLOCK_REALTIME, NULL, timer_id);
  printf("Result of creating timer = %d\n", result);

  // This prints (nil) because, apparently, the kernel is storing the value of 0
  // in a pointer-sized memory area
  printf("timer_id: %p\n", (void *) *timer_id);

  struct timespec ts = {5, 0};
  struct timespec ts_zero = {1, 0};
  struct itimerspec * its;
  its = (struct itimerspec *) malloc(sizeof(struct itimerspec));
  if(its == NULL){
    printf("Could not allocate memory for itimerspec\n");
  }
  its->it_value = ts;
  its->it_interval = ts_zero;
  printf("its.it_value.tv_sec: %ld\n", its->it_value.tv_sec);
  printf("its.it_value.tv_nsec: %ld\n", its->it_value.tv_nsec);
  printf("its.it_interval.tv_sec: %ld\n", its->it_interval.tv_sec);
  printf("its.it_interval.tv_nsec: %ld\n", its->it_interval.tv_nsec);

  result = timer_settime(*timer_id, 0, its, NULL);

  printf("Result of arming timer = %d; errno = %d, error = %s\n", result, errno, strerror(errno));

  // keep sleeping after successive timer alarms
  for(int i = 0; i < 3; i++){
    printf("Sleeping: %d\n", i);
    sleep(10);
  }

  printf("Returning\n");
  return 0;
}
