#include "Client.h"

#include <iostream>
#include <string>
#include <memory>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

Client::Client(int socket)
    : m_socket(socket)
{
    m_id = s_lastId++;
    m_thread = std::jthread(&Client::run, this);
}

Client::~Client()
{
    close(m_socket);
}

void Client::run()
{
    constexpr int bufferSize = 1024;
    char buffer[bufferSize];

    // TODO handling disconnecting client

    while(true)
    {
        // memset(buffer, 0, bufferSize);
        ssize_t readValue = ::read(m_socket, buffer, bufferSize);
        if(readValue < 0)
        {
            std::cerr << "Failed to read from client";
            continue;
        }
        std::cout << buffer << "\n";

        if(readValue > 0)
        {

            if(::send(m_socket, buffer, readValue, 0) < 0)
            {
                std::cerr << "Failed to sent message";
                continue;
            }
            std::cout << "Message sent back";
        }
    }
}
