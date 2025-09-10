#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
  int socket_fd = socket(AF_INET, SOCK_STREAM, 0); // return file descriptor
  sockaddr_in address;
  address.sin_family = AF_INET;
  address.sin_port = htons(8080);
  address.sin_addr.s_addr = INADDR_ANY;
  bind(socket_fd, (sockaddr *)&address, sizeof(address));
  while (true)
  {
    int state = listen(socket_fd, 0);
    int socket_connect = accept(socket_fd, NULL, NULL);
    std::string buffer[1024];
    recv(socket_connect, buffer, 1024, 0);
    std::cout << "Buffer is: " << buffer << "\n";
  }
}