#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h> // sleep

void *fun(void *);
void *fun2(void *);

int main(int, char**){

  int result;
  pthread_attr_t *attr = NULL;
  int *arg_1 = (int *) malloc(sizeof(int));
  *arg_1 = 1;

  pthread_t self = pthread_self();
  printf("Main thread id: %ld\n", self);

  pthread_t *thread_id_1 = (pthread_t *) malloc(sizeof(pthread_t));
  result = pthread_create(thread_id_1, attr, fun, (void *) arg_1);
  printf("pthread_create 1 result and thread_id: %d %ld\n", result, *thread_id_1);
  
  int *arg_2 = (int *) malloc(sizeof(int));
  *arg_2 = 100;

  pthread_t *thread_id_2 = (pthread_t *) malloc(sizeof(pthread_t));
  result = pthread_create(thread_id_2, attr, fun2, (void *) arg_2);
  printf("pthread_create 1 result and thread_id: %d %ld\n", result, *thread_id_2);

  // Join threads

  void **thread_exit_code = malloc(sizeof(void *));

  pthread_join(*thread_id_1, thread_exit_code);

  printf("Thread 1 exit code: %d\n", **((int **) thread_exit_code));

  pthread_join(*thread_id_2, thread_exit_code);

  printf("Thread 2 exit code: %d\n", **((int **) thread_exit_code));

  // print results

  printf("thread_id_1:%p\n", (void *)thread_id_1);
  printf("arg_1:%p %d\n", (void *)arg_1, *arg_1);

  printf("thread_id_2:%p\n", (void *)thread_id_2);
  printf("arg_2:%p %d\n", (void *)arg_2, *arg_2);

  // Lol, NO!
  // The result is put into arg
  //printf("Free thread_result:%p %d\n", *thread_result, **((int **)thread_result));
  //free(*thread_result);


  // free memory

  printf("Free thread_id:%p %ld\n", (void *)thread_id_1, *thread_id_1);
  free(thread_id_1);
  printf("Free thread_id:%p %ld\n", (void *)thread_id_2, *thread_id_2);
  free(thread_id_2);

  printf("Free arg_1:%p %d\n", (void *)arg_1, *arg_1);
  free(arg_1);

  printf("Free arg_2:%p %d\n", (void *)arg_2, *arg_2);
  free(arg_2);

  // The exit code will just point to the return value
  //printf("Free thread exit code: %p %d\n", *thread_exit_code, **((int **) thread_exit_code));


  return 0;
}

void *fun(void *arg){
  pthread_t self = pthread_self();
  printf("Thread 1 id: %ld\n", self);
  printf("Thread 1 got arg: %d\n", *((int *)arg));
  int *i = malloc(sizeof(int));
  *i = *((int *) arg) + 100;
  sleep(1);
  printf("Thread returning: %d\n", *i);
  pthread_exit((void *) i);
  //return (void *)i;
}

void *fun2(void *arg){
  pthread_t self = pthread_self();
  printf("Thread 2 id: %ld\n", self);
  printf("Thread 2 got arg: %d\n", *((int *)arg));
  sleep(1);
  *((int *) arg) = *((int *) arg) + 100;
  printf("Thread returning: %d\n", *((int *) arg));
  //return arg;
  pthread_exit(arg);
}
