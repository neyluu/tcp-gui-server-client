#include <iostream>
#include <format>

#include "ServerConnection.h"

#include "external/rl_gputex.h"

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

    int opt = 1;
    setsockopt(m_serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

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

void ServerConnection::start()
{
    m_isRunning = true;
    m_listenThread = std::jthread(&ServerConnection::run, this);
}

void ServerConnection::stop()
{
    m_isRunning = false;
    // ::close(m_serverSocket);
    // TODO clear clients ???

    if (m_serverSocket != -1)
    {
        ::shutdown(m_serverSocket, SHUT_RDWR);
        ::close(m_serverSocket);
        m_serverSocket = -1;
    }
}

void ServerConnection::run()
{
    while(m_isRunning)
    {
        sockaddr_in clientAddress{};
        socklen_t clientAddressLen = sizeof(clientAddress);

        int newSocket = ::accept(m_serverSocket, (sockaddr*) &clientAddress, &clientAddressLen);
        if(newSocket < 0)
        {
            if(!m_isRunning) break;
            if(errno == EINTR) continue;

            m_logs.add(Log(Log::ERROR, "Failed to accept connection"));
            continue;
        }

        std::unique_ptr<Client> newClient = std::make_unique<Client>(newSocket, m_logs);
        m_logs.add(
            Log(Log::INFO, std::format("Client id={} connected", newClient->getId()))
        );
        m_clients.push_back(std::move(newClient));
    }
}
