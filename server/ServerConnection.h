#ifndef TCP_GUI_SERVER_CLIENT_SERVERCONNECTION_H
#define TCP_GUI_SERVER_CLIENT_SERVERCONNECTION_H

#include <thread>
#include <iostream>
#include <string>
#include <memory>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet//in.h>
#include <unistd.h>
#include <vector>

#include "Client.h"


class ServerConnection
{
public:
    ~ServerConnection();

    void init(int port);
    void run();

private:

    int m_serverSocket = -1;

    sockaddr_in m_socketAddress {};
    std::jthread m_listenThread;
    std::vector<std::unique_ptr<Client>> m_clients;
};


#endif //TCP_GUI_SERVER_CLIENT_SERVERCONNECTION_H
