#include "ServerConnection.h"

ServerConnection::~ServerConnection()
{
    close(m_serverSocket);
    m_serverSocket = -1;
}

void ServerConnection::init(const int port)
{
    m_serverSocket = ::socket(AF_INET, SOCK_STREAM, 0);
    if(m_serverSocket < 0)
    {
        throw std::runtime_error("Failed to create socket");
    }

    // int opt = 1;
    // setsockopt(m_serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    m_socketAddress.sin_family = AF_INET;
    m_socketAddress.sin_addr.s_addr = INADDR_ANY;
    m_socketAddress.sin_port = ::htons(port);

    if(::bind(m_serverSocket, (sockaddr*) &m_socketAddress, sizeof(m_socketAddress)) < 0)
    {
        ::close(m_serverSocket);
        throw std::runtime_error("Failed to bind socket");
    }

    if(::listen(m_serverSocket, 1) < 0)
    {
        ::close(m_serverSocket);
        throw std::runtime_error("Failed to listen for connection");
    }
}

void ServerConnection::run()
{
    while(true)
    {
        socklen_t addressLen = sizeof(m_socketAddress);
        int newSocket = ::accept(m_serverSocket, (sockaddr*) &m_socketAddress, &addressLen);
        if(newSocket < 0)
        {
            std::perror("test");
            std::cerr << "Failed to accept connection";
            continue;
        }

        m_clients.emplace_back(std::make_unique<Client>(newSocket));
    }
}
