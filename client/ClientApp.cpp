#include "ClientApp.h"

#include <stdexcept>

#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"
#include "../common/ConnectionError.h"

ClientApp::ClientApp()
{
    InitWindow(m_windowWidth, m_windowHeight, "Client window");
    SetTargetFPS(60);
    rlImGuiSetup(true);

    ImGuiIO& io = ImGui::GetIO();
    io.FontGlobalScale = 1.5f;
}

ClientApp::~ClientApp()
{
    rlImGuiShutdown();
    CloseWindow();
}

void ClientApp::run()
{
    while(!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(DARKGRAY);

        rlImGuiBegin();
        ImGui::SetNextWindowPos({ 0, 0 });
        ImGui::SetNextWindowSize({ (float) GetScreenWidth(), (float) GetScreenHeight() });
        ImGui::Begin("UI", nullptr, flags);

        ImGui::Text("Client");
        ImGui::Spacing();

        initConnectionLayout();
        initMessagesLayout();
        initLogsLayout();

        ImGui::End();
        rlImGuiEnd();

        EndDrawing();
    }
}

void ClientApp::initConnectionLayout()
{
    ImGui::SeparatorText("Connection");
    if (ImGui::BeginTable("connection_settings", 2))
    {
        ImGui::TableNextColumn();
        ImGui::Text("IP address");
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputText("##ipaddress", m_ip, IM_COUNTOF(m_ip));

        ImGui::TableNextColumn();
        ImGui::Text("Port");
        ImGui::SetNextItemWidth(-FLT_MIN);
        ImGui::InputInt("##port", &m_port, 0, 0);

        ImGui::EndTable();
    }

    if(ImGui::Button("Connect"))
    {
        onConnect();
    }
    ImGui::SameLine();
    if(ImGui::Button("Disconnect"))
    {
        onDisconnect();
    }

    ImGui::Text("Status: ");
    ImGui::SameLine();
    ImGui::Text("%s", m_status.c_str());
}

void ClientApp::initMessagesLayout()
{
    ImGui::SeparatorText("Messages");

    ImGui::InputText("##message", m_message, IM_COUNTOF(m_message));
    ImGui::SameLine();

    if(ImGui::Button("Send"))
    {
        onSend();
    }
}

void ClientApp::initLogsLayout() const
{
    ImGui::SeparatorText("Logs");

    for(const auto& log : m_logs)
    {
        ImGui::Text("[%s] %s", log.stringLogType().c_str(), log.message.c_str());
    }
}

void ClientApp::onConnect()
{
    try
    {
        m_clientConnection.connect(m_ip, m_port);
        m_status = "Connected";
        m_logs.push_back(Log(Log::INFO, "Connected to server"));
    }
    catch(std::runtime_error& error)
    {
        m_logs.push_back(Log(Log::ERROR, error.what()));
    }
}

void ClientApp::onDisconnect()
{
    m_clientConnection.disconnect();
    m_status = "Disconnected";
    m_logs.push_back(Log(Log::INFO, "Disconnected"));
}

void ClientApp::onSend()
{
    try
    {
        m_clientConnection.send(m_message);
        m_logs.push_back(Log(Log::SENT, m_message));

        std::string receivedMessage = m_clientConnection.read();
        m_logs.push_back(Log(Log::RECEIVED, receivedMessage));
    }
    catch(ConnectionError& error)
    {
        m_status = "Disconnected";
        m_logs.push_back(Log(Log::ERROR, error.what()));
    }
    catch(std::runtime_error& error)
    {
        m_logs.push_back(Log(Log::ERROR, error.what()));
    }
}
