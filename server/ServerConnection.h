#ifndef TCP_GUI_SERVER_CLIENT_SERVERCONNECTION_H
#define TCP_GUI_SERVER_CLIENT_SERVERCONNECTION_H

#include <thread>
#include <memory>
#include <netinet//in.h>
#include <vector>

#include "Client.h"
#include "../common/Logs.h"
#include "../common/Log.h"

// This class was made based on this Medium.com article
// https://medium.com/@naseefcse/ip-tcp-programming-for-beginners-using-c-5bafb3788001

class ServerConnection
{
public:
    ServerConnection(Logs& logs)
        : m_logs(logs) {}
    ~ServerConnection();

    void init(int port);
    void start();
    void stop();

    int clientsCount() const { return m_clients.size(); }

private:
    void run();

    std::jthread m_listenThread;
    std::atomic<bool> m_isRunning = false;
    int m_serverSocket = -1;

    sockaddr_in m_socketAddress {};
    std::vector<std::unique_ptr<Client>> m_clients;
    Logs& m_logs;
};


#endif //TCP_GUI_SERVER_CLIENT_SERVERCONNECTION_H
