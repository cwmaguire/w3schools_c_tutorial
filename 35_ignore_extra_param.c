#include <stdio.h>

int num(int i){
  return i;
}

void x(void *y){
  int *i = (int *)y;
  printf("x:i = %i\n", *i);
}

int main(){

  // compiler warning
  int (*nums)(int, int) = (int (*)(int, int))num;
  int n = nums(1, 2);
  printf("Called num with two params via cast: %i\n", n);

  int i = 1;
  int j = 2;
  void *vi = (void *) &i;
  void *vj = (void *) &j;
  // compiler warning
  void (*x2)(void *, void *) = (void (*)(void *, void *))x;
  x2(vi, vj);

  // no warning: cast to special `void (*)(void)` first
  void (*void_x)(void) = (void (*)(void))x;
  void (*x3)(void *, void *) = (void (*)(void *, void*))void_x;
  x3(vi, vj);

  void (*x4)(void *, void *) = (void (*)(void *, void *))((void (*)(void))x);
  x4(vi, vj);

  return 0;
}
