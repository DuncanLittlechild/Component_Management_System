#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTMONITOR_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTMONITOR_H

#include <memory>
#include "CMS/Timer.h"
#include "CMS/checking_strategy/CheckingStrategy.h"
#include "CMS/components/ComponentData.h"
#include "CMS/components/ComponentID.h"
#include "checking_strategy/CrackStrategy.h"
#include "checking_strategy/StressStrategy.h"
#include "event_recorder/MaintenanceRecorder.h"
#include "alerts/AlertManager.h"
#include "CMS/components/FuelPumpComponentData.h"
#include "CMS/components/LandingGearComponentData.h"

class ComponentMonitor {
public:
    ComponentMonitor()
        : alertManager{AlertManager::Factory()}
        , alertRecorder{std::make_unique<AlertRecorder>()}
    {
        auto fuelPump {std::make_unique<FuelPump::Data>()};
        auto fuelPumpRecorder {std::make_unique<MaintenanceRecorder>()};
        auto fuelPumpStrategy {std::make_unique<CrackStrategy>()};

        fuelPump->PopulateCheckingStrategy(fuelPumpStrategy.get());
        fuelPump->SetEventRecorder(fuelPumpRecorder.get());
        fuelPumpRecorder->SetCheckingStrategy(fuelPumpStrategy.get());
        fuelPumpStrategy->SetAlertRecorder(alertRecorder.get());

        components.push_back(std::move(fuelPump));
        eventRecorders.push_back(std::move(fuelPumpRecorder));
        checkingStrategies.push_back(std::move(fuelPumpStrategy));

        auto landingGear {std::make_unique<LandingGear::Data>()};
        auto landingGearRecorder {std::make_unique<MaintenanceRecorder>()};
        auto landingGearStrategy {std::make_unique<StressStrategy>()};

        landingGear->PopulateCheckingStrategy(landingGearStrategy.get());
        landingGear->SetEventRecorder(landingGearRecorder.get());
        landingGearRecorder->SetCheckingStrategy(landingGearStrategy.get());
        landingGearStrategy->SetAlertRecorder(alertRecorder.get());

        components.push_back(std::move(landingGear));
        eventRecorders.push_back(std::move(landingGearRecorder));
        checkingStrategies.push_back(std::move(landingGearStrategy));
    }

    void Update(float s);
private:
    std::unique_ptr<AlertManager> alertManager{};
    std::unique_ptr<AlertRecorder> alertRecorder{};
    std::vector<std::unique_ptr<ComponentData>> components{};
    std::vector<std::unique_ptr<EventRecorder>> eventRecorders{};
    std::vector<std::unique_ptr<CheckingStrategy>> checkingStrategies{};

};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTMONITOR_H
