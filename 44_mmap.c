#include <sys/mman.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

void handle_error(char *msg){
  perror(msg);
  exit(EXIT_FAILURE);
}


int main(int, char **){

  char test[] = "test    ";
  char text[] = "hello";
  char path[] = "/home/c/dev/c_tutorial/z_file";
  int fd = open(path, O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);

  printf("Opened file %d\n", fd);

  if(fd == -1){
    printf("Failed to open %s\n", path);
  }

  // You can only write as many bytes as the file contains, so if we don't write something to this new file
  // then we won't have any memory to write to.
  // e.g. if you have a file with 0 bytes, you can map 100 bytes to it, but you can't
  // write to that memory.
  printf("Writing %s to %dn", test, fd);
  write(fd, test, strlen(test));
  printf("Copied %s to %dn", test, fd);

  printf("Mapping memory ...\n");
  void *map = mmap(NULL, 100, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

  if(map == MAP_FAILED){
    printf("Failed to map memory: %p; errno: %d - %s\n", map, errno, strerror(errno));
    handle_error("mmap");
  }
  printf("Mapped memory: %p\n", map);

  printf("Closing file %d\n", fd);
  close(fd);
  printf("Closed file %d\n", fd);

  printf("Copying %s to %p\n", text, map);
  strcpy((char *) map, text);
  printf("Copied %s to %p\n", text, map);

  printf("Unmapping %p\n", map);
  munmap(map, 10);
  printf("Unmapped %p\n", map);

  return 0;
}
