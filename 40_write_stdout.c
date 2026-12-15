#include <stdlib.h> // malloc
#include <string.h> // strcpy, strlen
#include <unistd.h> // STDOUT_FILENO

int main(int, char **){
  char *s; 
  s = malloc(sizeof(char) * 20);
  strcpy(s, "123456789012345678\n");
  write(STDOUT_FILENO, s, strlen(s));

  return 0;
}
