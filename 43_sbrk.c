#include <unistd.h>
#include <stdio.h>

int main(int, char **){

  //int location = *((int *) sbrk(0));
  
  void *v = sbrk(0);

  //int *loc = (int *)v;

  // This is the pointer to the start of our memory
  printf("Program data break location pointer: %p\n", v);

  //printf("Program data break location: %d\n", *loc);

  return 0;
}
