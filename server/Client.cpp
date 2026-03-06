#include "Client.h"

#include <iostream>
#include <format>
#include <string>
#include <memory>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

Client::Client(int socket, Logs& logs)
    : m_socket(socket), m_logs(logs)
{
    m_id = s_lastId++;
    m_thread = std::jthread(&Client::run, this);
}

Client::~Client()
{
    close(m_socket);
    m_logs.add(Log(Log::INFO, std::format("Closing client id={}", m_id)));
}

void Client::run()
{
    constexpr int bufferSize = 1024;
    char buffer[bufferSize];

    while(true)
    {
        ssize_t readValue = ::read(m_socket, buffer, bufferSize);
        if(readValue == 0)
        {
            m_logs.add(Log(Log::ERROR, std::format("Client id={} disconnected", m_id)));
            break;
        }

        if(readValue < 0)
        {
            m_logs.add(Log(Log::ERROR, std::format("Failed to read from client id={}", m_id)));
            continue;
        }

        std::string_view message(buffer, readValue);
        m_logs.add(Log(Log::RECEIVED, std::format("{} from client id={}", message, m_id)));

        if(readValue > 0)
        {

            if(::send(m_socket, buffer, readValue, 0) < 0)
            {
                m_logs.add(Log(Log::ERROR, std::format("Failed to sent message to client id={}", m_id)));
                continue;
            }

            m_logs.add(Log(Log::SENT, std::format("{} sent back to client id={}", message, m_id)));
        }
    }
}
