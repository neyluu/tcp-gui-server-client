#include <iostream>
#include <format>

#include "ServerIterationConnection.h"


ServerConnection::~ServerConnection()
{
    stop();
}

void ServerConnection::init(const int port)
{
    m_serverSocket = ::socket(AF_INET, SOCK_STREAM, 0);
    if(m_serverSocket < 0)
    {
        throw std::runtime_error("Failed to create socket");
    }

    int opt = 1;
    ::setsockopt(m_serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    m_socketAddress.sin_family = AF_INET;
    m_socketAddress.sin_addr.s_addr = INADDR_ANY;
    m_socketAddress.sin_port = ::htons(port);

    if(::bind(m_serverSocket, (sockaddr*) &m_socketAddress, sizeof(m_socketAddress)) < 0)
    {
        ::close(m_serverSocket);
        throw std::runtime_error("Failed to bind socket");
    }

    if(::listen(m_serverSocket, 3) < 0)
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
        sockaddr_in clientAddress {};
        socklen_t clientAddressLen = sizeof(clientAddress);

        int clientSocket = ::accept(m_serverSocket, (sockaddr*) &clientAddress, &clientAddressLen);
        if(clientSocket < 0)
        {
            if(!m_isRunning) break;
            if(errno == EINTR) continue;

            m_logs.add(Log(Log::ERROR, "Failed to accept connection"));
            continue;
        }

        m_isBusy = true;
        m_clientId++;

        handleClient(clientSocket);

        ::close(clientSocket);
        m_isBusy = false;
    }
}

void ServerConnection::handleClient(int clientSocket)
{
    constexpr int bufferSize = 1024;
    char buffer[bufferSize];

    while(true)
    {
        ssize_t readValue = ::read(clientSocket, buffer, bufferSize);
        if(readValue == 0)
        {
            m_logs.add(Log(Log::ERROR, std::format("Client id={} disconnected", m_clientId)));
            break;
        }

        if(readValue < 0)
        {
            m_logs.add(Log(Log::ERROR, std::format("Failed to read from client id={}", m_clientId)));
            continue;
        }

        std::string_view message(buffer, readValue);
        m_logs.add(Log(Log::RECEIVED, std::format("{} from client id={}", message, m_clientId)));

        if(::send(clientSocket, buffer, readValue, 0) < 0)
        {
            m_logs.add(Log(Log::ERROR, std::format("Failed to sent message to client id={}", m_clientId)));
            continue;
        }

        m_logs.add(Log(Log::SENT, std::format("{} sent back to client id={}", message, m_clientId)));
    }
}
