#ifndef TCP_GUI_SERVER_CLIENT_SERVERCONNECTION_H
#define TCP_GUI_SERVER_CLIENT_SERVERCONNECTION_H

#include <thread>
#include <memory>
#include <netinet/in.h>
#include <vector>

#include "../common/Logs.h"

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
    bool isBusy() { return m_isBusy; }

private:
    void run();
    void handleClient(int clientSocket);

    const int m_maxClients = 3;
    bool m_isBusy = false;

    std::jthread m_listenThread;
    std::atomic<bool> m_isRunning = false;
    int m_serverSocket = -1;
    sockaddr_in m_socketAddress {};

    Logs& m_logs;

    inline static int m_clientId = -1;
};


#endif //TCP_GUI_SERVER_CLIENT_SERVERCONNECTION_H
