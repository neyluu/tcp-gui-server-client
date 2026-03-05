#include <iostream>
#include <string>
#include <memory>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#include "ServerConnection.h"

#define PORT 7779
#define BUFFER_SIZE 1024

int main()
{
    ServerConnection serverConnection;

    try
    {
        serverConnection.init(PORT);
        serverConnection.run();
    }
    catch(std::runtime_error& error)
    {
        std::cout << error.what();
    }


    // int server_fd, new_socket;
    // sockaddr_in address;
    // char buffer[BUFFER_SIZE] = {0};
    //
    // server_fd = socket(AF_INET, SOCK_STREAM, 0);
    // if(server_fd == 0)
    // {
    //     std::cerr << "Failed to create socket";
    //     return 1;
    // }
    //
    // address.sin_family = AF_INET;
    // address.sin_addr.s_addr = INADDR_ANY;
    // address.sin_port = htons(PORT);
    //
    // if(bind(server_fd, (struct sockaddr*) &address, sizeof(address)) < 0)
    // {
    //     std::cerr << "Failed to bind socket";
    //     return 1;
    // }
    //
    // if(listen(server_fd, 3) < 0)
    // {
    //     std::cerr << "Failed to listen for connection";
    //     return 1;
    // }
    //
    // int addrlen = sizeof(address);
    // new_socket = accept(server_fd, (struct sockaddr*) &address, (socklen_t*) &addrlen);
    // if(new_socket < 0)
    // {
    //     std::cerr << "Failed to accept connection";
    //     return 1;
    // }
    //
    // ssize_t valread = read(new_socket, buffer, BUFFER_SIZE);
    // std::cout << buffer << "\n";
    // send(server_fd, buffer, valread, 0);
    //
    // close(new_socket);
    // close(server_fd);
}