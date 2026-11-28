#include "dl_imgui.h"
#include "CMS/ComponentMonitor.h"
#include "CMS/components/FuelPumpComponentData.h"
#include "imgui_internal.h"
#include "rlImGui.h"
#include "imgui.h"
#include <cassert>

void DL_ImGui::InitImGui()
{
    rlImGuiSetup(true);
    ImGuiIO& io {ImGui::GetIO()};
    io.FontGlobalScale = 2;

}

void DL_ImGui::DrawImGui(ComponentMonitor& monitor)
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
    auto& components {monitor.GetComponents()};
    auto fuelPump {dynamic_cast<FuelPump::Data*>(components[0].get())};
    assert(fuelPump != nullptr);
    auto landingGear {dynamic_cast<LandingGear::Data*>(components[1].get())};
    assert(landingGear != nullptr);
    auto alertManager {monitor.GetAlertManager()};

    auto& strategies {monitor.GetCheckingStrategies()};

    auto alert {monitor.GetAlertManager()};

    ImGui::Begin("tab", nullptr, flags);
    ImGui::SeparatorText("Components");
    if (ImGui::BeginTable("componentTable", 2, ImGuiTableFlags_BordersInnerV)) {
        ImGui::TableNextColumn();
        ImGui::Text("Fuel Pump");
        if(ImGui::Button(fuelPump->GetOn() ? "On" : "Off"))
        {
            fuelPump->SetOn(!fuelPump->GetOn());
        }
        ImGui::Text("Pressure: %f", fuelPump->GetOutputPressure());

        ImGui::TableNextColumn();
        ImGui::Text("Landing Gear");
        if(ImGui::Button("Retract"))
        {
            landingGear->TryRetract();
        }
        ImGui::SameLine();
        if(ImGui::Button("Extend"))
        {
            landingGear->TryExtend();
        }

        ImGui::Text(LandingGear::Data::STATESTRINGS[landingGear->GetState()].c_str());
        ImGui::Text("Progress: %d", (int)(landingGear->GetTransitProgress() * 100));
        ImGui::EndTable();
    }
    ImGui::SeparatorText("Strategies");
    if(ImGui::BeginTable("eventsTable", 2, ImGuiTableFlags_BordersInnerV))
    {
        ImGui::TableNextColumn();
        ImGui::Text("Fuel Pump Strategy");
        ImGui::Text("Damage Factor: %f", strategies[0]->GetDamageFactor());
        ImGui::TableNextColumn();
        ImGui::Text("Landing Gear Strategy");
        ImGui::Text("Damage Factor: %f", strategies[1]->GetDamageFactor());
        ImGui::EndTable();
    }
    ImGui::SeparatorText("Alerts");
#if PRODUCTION_BUILD == 0
    ImGui::Text("Popup alerts: %d", alert->GetAlerts()[0]->alertCount);
    ImGui::Text("Email alerts: %d", alert->GetAlerts()[1]->alertCount);
#endif
    ImGui::End();
    rlImGuiEnd();
}

void DL_ImGui::QuitImGui()
{
    rlImGuiEnd();
}