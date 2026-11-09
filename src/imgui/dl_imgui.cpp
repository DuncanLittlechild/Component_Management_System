#include "dl_imgui.h"
#include "rlImGui.h"
#include "imgui.h"

void DL_ImGui::InitImGui()
{
    rlImGuiSetup(true);
}

void DL_ImGui::DrawImGui()
{
    rlImGuiBegin();

    // Set ImGui window to the size of the main window
    ImGuiViewport* viewPort {ImGui::GetMainViewport()};
    ImGui::SetNextWindowPos(viewPort->Pos);
    ImGui::SetNextWindowSize(viewPort->Size);

    // Set ImGui window flags to fill the whole viewport and disable the ability to
    // collapse them, resize them, and move them. Also removes all title bars and
    // borders        
    ImGuiWindowFlags flags {
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoBackground
    };

    ImGui::Begin("tab", nullptr, flags);
    ImGui::Text("Working");
    ImGui::End();

    rlImGuiEnd();
}

void DL_ImGui::QuitImGui()
{
    rlImGuiEnd();
}