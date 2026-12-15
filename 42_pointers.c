#include <stdio.h>
#include <stdlib.h>

/* What is this garbage?
 *
 * I needed to play around with pointers to pointers to wrap my head around them.
 */

/* Note to self: char** argv isn't an array of chars, it's a pointer to an array of chars
 * In other words, a pointer to a string.
 * If you want to swap out a string, you need a pointer to the pointer to the first character,
 * then you can point to pointer to a different first character of a different string.
 *
 * char **c -> *d -> 'abc\0'  - *d actually points to 'a', but *(d+1) / d[1] points to 'b'
 * char **c -> *e -> 'def\0'
 *
 */

int main(int, char**){

  int i = 1;

  int *j = malloc(sizeof(int));
  *j = 1;

  printf("i: %d; j: %d\n", i, *j);

  //int **k = malloc(sizeof(int) * 10);
  int *k;
  k = (int *) calloc(10, sizeof(int));
  k[0] = 2;
  *(k + 1) = 3;

  printf("i: %d; j: %d; k[0]: %d; k[1]: %d\n", i, *j, k[0], *(k+1));

  int **l = (int **) calloc(5, sizeof(int *));
  *l = (int *) calloc(10, sizeof(int));
  **l = 4;
  printf("**l: %d\n", **l);

  printf("Assign to *(*l+1)\n");
  *(*l+1) = 5;
  printf("*(*l+1): %d\n", *(*l+1));
  printf("(*l)[1]: %d\n", (*l)[1]);
  printf("l[0][1]: %d\n", l[0][1]);

  printf("Assign to *l[1]\n");
  (*l)[1] = 5; // *l[1] doesn't work; I'm curious if [1] has precedence over *

  printf("Assign to *l[2]\n");
  (*l)[1] = 7;

  printf("Assign to l[0][2]\n");
  (l[0])[2] = 6;

  printf("Finished assignments\n");

  printf("i: %d; j: %d; k[0]: %d; k[1]: %d; **l: %d, *l[1]: %d, l[0][2]: %d\n",
         i, *j, k[0], *(k+1), **l, (*l)[1], (l[0])[2]);

  return 0;

}
