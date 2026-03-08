#ifndef TCP_GUI_SERVER_CLIENT_SERVERCONNECTION_H
#define TCP_GUI_SERVER_CLIENT_SERVERCONNECTION_H

#include <thread>
#include <memory>
#include <netinet/in.h>
#include <vector>

#include "Client.h"
#include "../common/Logs.h"

// This class was made based on this Medium.com article
// https://medium.com/@naseefcse/ip-tcp-programming-for-beginners-using-c-5bafb3788001

using Clients = std::vector<std::unique_ptr<Client>>;

class ServerConnection
{
public:
    ServerConnection(Logs& logs)
        : m_logs(logs) {}
    ~ServerConnection();

    void init(int port);
    void start();
    void stop();
    void cleanup();

    int clientsCount()
    {
        std::unique_lock lock(m_clientsMutex);
        return m_clients.size();
    }

private:
    void run();

    const int m_maxClients = 3;

    std::jthread m_listenThread;
    std::atomic<bool> m_isRunning = false;
    int m_serverSocket = -1;
    sockaddr_in m_socketAddress {};

    std::mutex m_clientsMutex;
    Clients m_clients;

    Logs& m_logs;
};


#endif //TCP_GUI_SERVER_CLIENT_SERVERCONNECTION_H
