#include "ClientConnection.h"

#include <string>
#include <memory>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cstring>

#include <../common/ConnectionError.h>

ClientConnection::~ClientConnection()
{
    this->disconnect();
}

void ClientConnection::connect(const std::string& ip, const int port)
{
    m_socket = ::socket(AF_INET, SOCK_STREAM, 0);
    if(m_socket < 0)
    {
        throw std::runtime_error("Failed to create socket");
    }

    m_serverAddress.sin_family = AF_INET;
    m_serverAddress.sin_port = ::htons(port);
    if(::inet_pton(AF_INET, ip.c_str(), &m_serverAddress.sin_addr) <= 0)
    {
        ::close(m_socket);
        throw std::runtime_error("Invalid address");
    }

    timeval timeout;
    timeout.tv_sec = 5;
    timeout.tv_usec = 0;

    setsockopt(m_socket, SOL_SOCKET, SO_RCVTIMEO, &timeout,sizeof timeout);
    setsockopt(m_socket, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof timeout);

    int connectionResult = ::connect(m_socket, (sockaddr*) &m_serverAddress, sizeof(m_serverAddress));
    if(connectionResult < 0)
    {
        ::close(m_socket);
        throw std::runtime_error("Connection failed");
    }

    char buffer[8] = {0};
    ssize_t readValue = ::read(m_socket, buffer, sizeof(buffer));

    if(readValue != 0 && strcmp(buffer, "::BUSY") == 0)
    {
        ::close(m_socket);
        throw std::runtime_error("Server busy");
    }
}

void ClientConnection::send(const std::string& message) const
{
    ssize_t res = ::send(m_socket, message.c_str(), message.length(), 0);
    if(res < 0)
    {
        if( ! (errno == EINTR || errno == EAGAIN))
        {
            disconnect();
            throw ConnectionError("Failed to conenct with server");
        }

        throw std::runtime_error("Failed to sent message");
    }
}

std::string ClientConnection::read() const
{
    constexpr int bufferSize = 1024;
    char buffer[bufferSize];

    ssize_t readValue = ::read(m_socket, buffer, bufferSize);
    if(readValue == 0)
    {
        disconnect();
        throw ConnectionError("Failed to connect with server");
    }
    if(readValue < 0)
    {
        if( ! (errno == EINTR || errno == EAGAIN))
        {
            disconnect();
            throw ConnectionError("Failed to connect with server");
        }

        throw std::runtime_error("Failed to read message");
    }

    return std::string(buffer, readValue);
}

void ClientConnection::disconnect() const
{
    ::close(m_socket);
}
