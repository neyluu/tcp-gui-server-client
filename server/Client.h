#ifndef TCP_GUI_SERVER_CLIENT_CLIENT_H
#define TCP_GUI_SERVER_CLIENT_CLIENT_H

#include <thread>

class Client
{
public:
    Client(int socket);
    ~Client();

private:
    void run();

    int m_id;
    int m_socket;
    std::jthread m_thread;

    inline static int s_lastId = 0;
};


#endif //TCP_GUI_SERVER_CLIENT_CLIENT_H