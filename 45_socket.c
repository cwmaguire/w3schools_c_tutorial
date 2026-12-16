#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

void server(int, char[108], struct sockaddr_un *, pid_t);
void client(int, char[108], struct sockaddr_un *);

int main(int, char**){

  char path[108] = "/home/c/dev/c_tutorial/z_socket";

  struct sockaddr_un *a = (struct sockaddr_un *) malloc(sizeof(struct sockaddr_un));

  // clear out the sockaddr_un structure
  memset(a, 0, sizeof(struct sockaddr_un));

  a->sun_family = AF_UNIX;
  strcpy(a->sun_path, path);

  int s = socket(AF_UNIX, SOCK_STREAM, 0);

  printf("Socket: %d - %d - %s\n", s, errno, strerror(errno));

  pid_t child_pid = fork();
  pid_t pid = getpid();

  if(child_pid == 0){
    pid_t parent_pid = getppid();
    printf("Hello from the child process: %i; I'm a child of %i\n", pid, parent_pid);

    client(s, path, a);
  }else{
    printf("Hello from the parent process: %i\n", pid);

    server(s, path, a, child_pid);
  }

  return 0;
}


void server(int s, char path[108], struct sockaddr_un *a, pid_t child_pid){
  int b = bind(s, (struct sockaddr *) a, sizeof(struct sockaddr_un));

  printf("Bind: %d (result %d) - %d - %s\n", s, b, errno, strerror(errno));
  errno = 0;

  char *buf = (char *) calloc(100, sizeof(char));

  //ssize_t bytes = read(s, (void *) buf, 100);
  //printf("Read: %ld bytes - %d - %s\n", bytes, errno, strerror(errno));

  socklen_t sockaddr_size = sizeof(a);

  for(int i = 0; i < 5; i++){
    ssize_t bytes = recvfrom(s,  buf, 100, 0, (struct sockaddr *) &a, &sockaddr_size);
    printf("Recv %d: %ld bytes - %d - %s\n", i, bytes, errno, strerror(errno));
    errno = 0;
    sleep(1);
  }

  close(s);

  printf("Close: %d - %s\n", errno, strerror(errno));
  errno = 0;

  remove(path);

  printf("Remove: %d - %s\n", errno, strerror(errno));
  errno = 0;

  printf("Wait: %d - %s\n", errno, strerror(errno));
  errno = 0;

  printf("Waiting for child pid %d\n", child_pid);
  waitpid(child_pid, NULL, 0);

  return;
}

void client(int s, char[108], struct sockaddr_un *a){

  sleep(1);

  char *buf = (char *) calloc(100, sizeof(char));

  strcpy(buf, "Message the best");

  connect(s, (struct sockaddr *) a, sizeof(struct sockaddr_un));

  printf("Connect: %d - %d - %s\n", s, errno, strerror(errno));
  errno = 0;

  ssize_t bytes_sent = write(s, buf, strlen(buf));

  printf("Write: %ld bytes - %d - %s\n", bytes_sent, errno, strerror(errno));
  errno = 0;

  return;
}
