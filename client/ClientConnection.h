#ifndef TCP_CLIENTCONNECTION_H
#define TCP_CLIENTCONNECTION_H

#include <string>
#include <netinet/in.h>

// This class was made based on this Medium.com article
// https://medium.com/@naseefcse/ip-tcp-programming-for-beginners-using-c-5bafb3788001

class ClientConnection
{
public:
    ~ClientConnection();

    void connect(const std::string& ip, int port);
    void send(const std::string& message) const;
    std::string read() const;
    void disconnect() const;
    bool isConnected() const { return m_isConnected; }
private:
    bool m_isConnected = false;

    sockaddr_in m_serverAddress {};
    int m_socket = 0;
};


#endif //TCP_CLIENTCONNECTION_H