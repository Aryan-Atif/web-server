#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/sendfile.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main()
{
  int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in addr = {AF_INET, 0x481f, 0};
  bind (socket_fd, (struct sockaddr *) &addr, sizeof(addr));

  listen(socket_fd, 10);
  socklen_t addr_size = sizeof(addr);
/*  int client_fd = accept(socket_fd,  (struct sockaddr *) &addr,  &addr_size);*/
  int client_fd = accept(socket_fd,  (struct sockaddr *) 0,  0);

  char buf[256] = {0};
  int received = recv(client_fd, buf, 256, 0);
  
  char* file = buf+5; // Remove "GET /"
  *strchr(file, ' ') = 0;
  int open_fd = open(file, O_RDONLY);

  sendfile(client_fd, open_fd, 0, 128);
  close(client_fd); 
  close(open_fd); 
  close(socket_fd); 
  return 0;
}
