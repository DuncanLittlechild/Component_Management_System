#include "CMS/ComponentMonitor.h"
#include "CMS/alerts/PopupAlert.h"
#include "imgui/dl_imgui.h"
#include "raylib.h"
#include "rlImGui.h"
#include "imgui.h"
#include "core/global_consts.h"
#include <atomic>
#include <csignal>

LOCAL std::atomic<bool> PROCESSQUIT {false};

extern "C" void onTerminationSignalReceived(int)
{
    PROCESSQUIT = true;
}

int main ()
{
    InitWindow(1280, 720, "Test");
    SetTargetFPS(30);

    // Catch quit signals so that the program exits 
    // cleanly
    std::signal(SIGINT, onTerminationSignalReceived);
    std::signal(SIGTERM, onTerminationSignalReceived);
    // Checks for windows specific signals
#if defined (_WIN32)
    std::signal(SIGBREAK, onTerminationSignalReceived);
#elif (__linux__ || __APPLE__)
    std::signal(SIGHUP, onTerminationSignalReceived);
#endif
    DL_ImGui::InitImGui();
    ComponentMonitor monitor{};
    while (!WindowShouldClose() && !PROCESSQUIT)
    {
        BeginDrawing();
        ClearBackground(BLACK);
        monitor.Update(GetFrameTime());
        DL_ImGui::DrawImGui(monitor);

        EndDrawing();
    }

    DL_ImGui::QuitImGui();
    CloseWindow();
    return 0;
}