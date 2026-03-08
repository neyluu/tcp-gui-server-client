#ifndef TCP_CLIENTAPP_H
#define TCP_CLIENTAPP_H

#include <string>
#include <vector>

#include "imgui.h"

#include "ClientConnection.h"
#include "../common/Log.h"


class ClientApp
{
public:
    ClientApp();
    ~ClientApp();

    void run();
private:
    void initConnectionLayout();
    void initMessagesLayout();
    void initLogsLayout() const;

    void onConnect();
    void onDisconnect();
    void onSend();

    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize;
    const int m_windowWidth = 600;
    const int m_windowHeight = 400;

    ClientConnection m_clientConnection;
    std::vector<Log> m_logs;

    char m_ip[16] = "127.0.0.1";
    char m_message[1024] = "";
    int m_port = 8080;
    std::string m_status = "Disconnected";
};


#endif //TCP_CLIENTAPP_H