#ifndef TCP_GUI_SERVER_CLIENT_CLIENT_H
#define TCP_GUI_SERVER_CLIENT_CLIENT_H

#include <thread>

#include "../common/Logs.h"

class Client
{
public:
    Client(int socket, Logs& logs);
    ~Client();

    void stop();
    int getId() const { return m_id; }
    bool isDead() const { return m_isDead; }

private:
    void run();

    int m_id;
    bool m_isDead = false;

    int m_socket;
    std::atomic<bool> m_isRunning = true;
    std::jthread m_thread;

    Logs& m_logs;
    inline static int s_lastId = 0;
};


#endif //TCP_GUI_SERVER_CLIENT_CLIENT_H