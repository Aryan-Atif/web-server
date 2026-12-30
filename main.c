#include <netinet/in.h>
#include <stdlib.h>
#include <sys/socket.h>

int main()
{
  int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in addr = {AF_INET, 0x481f, 0};
  bind (socket_fd, (struct sockaddr *) &addr, sizeof(addr));

  listen(socket_fd, 0);
  socklen_t addr_size = sizeof(addr);
  int client_fd = accept(socket_fd,  (struct sockaddr *) &addr,  &addr_size);


  return 0;
}
