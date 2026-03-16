#ifndef TCP_GUI_SERVER_CLIENT_SERVERAPP_H
#define TCP_GUI_SERVER_CLIENT_SERVERAPP_H

#include <vector>

#include "imgui.h"

#include "ServerIterationConnection.h"
#include "../common/Log.h"
#include "../common/Logs.h"

class ServerApp
{
public:
    ServerApp();
    ~ServerApp();

    void run();

private:
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize;
    const int m_windowWidth = 600;
    const int m_windowHeight = 700;

    Logs m_logs;
    ServerConnection m_serverConnection {m_logs};

    int m_port = 8080;
    std::string m_status = "Not running";
};


#endif //TCP_GUI_SERVER_CLIENT_SERVERAPP_H