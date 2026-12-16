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

  // requires 2 for a single byte: you have to provide for the \0 null terminator
  char c[2] = "a";
  printf("SERVER: char a strlen is %ld\n", strlen(c)); // reports 1, not 2

  char path[108] = "/home/c/dev/c_tutorial/z_socket";
  printf("SERVER: char path strlen is %ld (does not include \\0)\n", strlen(path)); // reports 1, not 2

  struct sockaddr_un *a = (struct sockaddr_un *) malloc(sizeof(struct sockaddr_un));

  // clear out the sockaddr_un structure
  memset(a, 0, sizeof(struct sockaddr_un));

  a->sun_family = AF_UNIX;
  strncpy(a->sun_path, path, strlen(path) + 1);

  int s = socket(AF_UNIX, SOCK_STREAM, 0);

  printf("SERVER: Socket: %d - %d - %s\n", s, errno, strerror(errno));

  pid_t child_pid = fork();
  pid_t pid = getpid();

  if(child_pid == 0){
    pid_t parent_pid = getppid();
    printf("CLIENT: Hello from the child process: %i; I'm a child of %i\n", pid, parent_pid);

    client(s, path, a);
  }else{
    printf("SERVER: Hello from the parent process: %i\n", pid);

    server(s, path, a, child_pid);
  }

  return 0;
}


/* The server has to do several things (see unix(7) for an example):
 * 1. create its own socket
 * 2. bind an address (e.g. a file path for a socket file)
 * 3. listen - mark the socket as listening
 * 4. accept - accept a connection from another socket
 *   NOTE: this returns the CLIENT SOCKET file descriptor
 * 5. read - this blocks unless you use the non-blocking option
 * 6. close the socket
 * 7. remove the socket file (if you plan to use it again)
 */
void server(int s, char path[108], struct sockaddr_un *a, pid_t child_pid){

  int b = bind(s, (struct sockaddr *) a, sizeof(struct sockaddr_un));
  printf("SERVER: Bind: %d (result %d) - %d - %s\n", s, b, errno, strerror(errno));
  errno = 0;

  char *buf = (char *) calloc(100, sizeof(char));

  //ssize_t bytes = read(s, (void *) buf, 100);
  //printf("Read: %ld bytes - %d - %s\n", bytes, errno, strerror(errno));

  socklen_t sockaddr_size = sizeof(a);

  int listen_return = listen(s, 20);
  if(listen_return == -1){
    printf("SERVER: listen returned -1\n");
  }
  printf("SERVER: Listen: %d (result %d) - %d - %s\n", s, listen_return, errno, strerror(errno));

  int s2 = accept(s, NULL, NULL);
  printf("SERVER: Accept: to %d from %d - %d - %s\n", s, s2, errno, strerror(errno));
  errno = 0;

  for(int i = 0; i < 5; i++){
    ssize_t bytes = recvfrom(s2, buf, 100, 0, (struct sockaddr *) &a, &sockaddr_size);
    printf("SERVER: Recv %d: %ld bytes - %d - %s\n", i, bytes, errno, strerror(errno));
    errno = 0;
    if(bytes > 0){
      printf("SERVER: received %s\n", buf);
    }
    sleep(1);
  }

  close(s);

  printf("SERVER: Close: %d - %s\n", errno, strerror(errno));
  errno = 0;

  remove(path);

  printf("SERVER: Remove: %d - %s\n", errno, strerror(errno));
  errno = 0;

  printf("SERVER: Wait: %d - %s\n", errno, strerror(errno));
  errno = 0;

  printf("SERVER: Waiting for child pid %d\n", child_pid);
  waitpid(child_pid, NULL, 0);

  return;
}

void client(int, char[108], struct sockaddr_un *a){

  int s = socket(AF_UNIX, SOCK_STREAM, 0);

  sleep(1);

  char *buf = (char *) calloc(100, sizeof(char));

  strcpy(buf, "Message the best");

  connect(s, (struct sockaddr *) a, sizeof(struct sockaddr_un));

  printf("CLIENT: Connect: %d - %d - %s\n", s, errno, strerror(errno));
  errno = 0;

  ssize_t bytes_sent = write(s, buf, strlen(buf));

  printf("CLIENT: Write: %ld bytes - %d - %s\n", bytes_sent, errno, strerror(errno));
  errno = 0;

  return;
}
