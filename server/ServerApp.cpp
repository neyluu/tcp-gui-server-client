#include "ServerApp.h"

#include "raylib.h"
#include "imgui.h"
#include "rlImGui.h"

ServerApp::ServerApp()
{
    InitWindow(m_windowWidth, m_windowHeight, "Server window");
    SetTargetFPS(60);
    rlImGuiSetup(true);

    ImGuiIO& io = ImGui::GetIO();
    io.FontGlobalScale = 1.5f;
}

ServerApp::~ServerApp()
{
    rlImGuiShutdown();
    CloseWindow();
}

void ServerApp::run()
{
    while(!WindowShouldClose())
    {
        m_serverConnection.cleanup();

        BeginDrawing();
        ClearBackground(DARKGRAY);

        rlImGuiBegin();
        ImGui::SetNextWindowPos({0, 0});
        ImGui::SetNextWindowSize({(float) GetScreenWidth(), (float) GetScreenHeight()});
        ImGui::Begin("UI", nullptr, flags);

        ImGui::Text("Server");
        ImGui::Spacing();

        ImGui::SeparatorText("Connection");
        ImGui::Text("Port");
        ImGui::SameLine();
        ImGui::InputInt("##port", &m_port, 0, 0);

        if(ImGui::Button("Start"))
        {
            try
            {
                m_serverConnection.init(m_port);
                m_serverConnection.start();
                m_status = "Running";
                m_logs.add(Log(Log::INFO, "Server started"));
            }
            catch(std::runtime_error& error)
            {
                m_logs.add(Log(Log::ERROR, error.what()));
            }
        }
        ImGui::SameLine();
        if(ImGui::Button("Stop"))
        {
            m_serverConnection.stop();
            m_status = "Not running";
            m_logs.add(Log(Log::INFO, "Server stopped"));
        }

        ImGui::Text("Status: ");
        ImGui::SameLine();
        ImGui::Text("%s", m_status.c_str());

        ImGui::Text("Clients connected: ");
        ImGui::SameLine();
        ImGui::Text("%d", m_serverConnection.clientsCount());

        ImGui::SeparatorText("Logs");

        for(const Log& log : m_logs.getAll())
        {
            ImGui::Text("[%s] %s", log.stringLogType().c_str(), log.message.c_str());
        }

        ImGui::End();
        rlImGuiEnd();

        EndDrawing();
    }
}
