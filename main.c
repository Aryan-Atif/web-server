#include <netinet/in.h>
#include <stdlib.h>
#include <sys/socket.h>

int main()
{
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in addr = {AF_INET, 0x481f, 0};

  bind (fd, (struct sockaddr *) &addr, sizeof(addr));


  return 0;
}
