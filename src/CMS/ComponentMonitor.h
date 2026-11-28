#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTMONITOR_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTMONITOR_H

#include <memory>
#include "CMS/Timer.h"
#include "CMS/checking_strategy/CheckingStrategy.h"
#include "CMS/components/ComponentData.h"
#include "CMS/components/ComponentID.h"
#include "checking_strategy/CrackStrategy.h"
#include "checking_strategy/StressStrategy.h"
#include "recorders/MaintenanceEventMediator.h"
#include "recorders/MaintenanceAlertMediator.h"
#include "alerts/AlertManager.h"
#include "CMS/components/FuelPumpComponentData.h"
#include "CMS/components/LandingGearComponentData.h"

class ComponentMonitor {
public:
    ComponentMonitor()
        : alertManager{AlertManager::Factory()}
    {
        auto aMediator{std::make_unique<MaintenanceAlertMediator>()};
        aMediator->SetAlertManager(alertManager.get());
        alertMediator = std::move(aMediator);

        auto fuelPump {std::make_unique<FuelPump::Data>()};
        auto fuelPumpMediator {std::make_unique<MaintenanceEventMediator>()};
        auto fuelPumpStrategy {std::make_unique<CrackStrategy>()};

        fuelPumpStrategy->PopulateMaterialDataFields(*fuelPump->GetMaterialData());
        fuelPump->SetEventMediator(fuelPumpMediator.get());
        fuelPumpMediator->SetCheckingStrategy(fuelPumpStrategy.get());
        fuelPumpStrategy->SetAlertMediator(alertMediator.get());

        components.push_back(std::move(fuelPump));
        eventMediators.push_back(std::move(fuelPumpMediator));
        checkingStrategies.push_back(std::move(fuelPumpStrategy));

        auto landingGear {std::make_unique<LandingGear::Data>()};
        auto landingGearMediator {std::make_unique<MaintenanceEventMediator>()};
        auto landingGearStrategy {std::make_unique<StressStrategy>()};

        landingGearStrategy->PopulateMaterialDataFields(*landingGear->GetMaterialData());
        landingGear->SetEventMediator(landingGearMediator.get());
        landingGearMediator->SetCheckingStrategy(landingGearStrategy.get());
        landingGearStrategy->SetAlertMediator(alertMediator.get());

        components.push_back(std::move(landingGear));
        eventMediators.push_back(std::move(landingGearMediator));
        checkingStrategies.push_back(std::move(landingGearStrategy));
    }

    void Update(float s);

    AlertManager* GetAlertManager() { return alertManager.get(); }
    AlertMediator* GetAlertMediator() { return alertMediator.get(); }
    std::vector<std::unique_ptr<ComponentData>>& GetComponents() { return components; }
    std::vector<std::unique_ptr<EventMediator>>& GetEventMediators() { return eventMediators; }
    std::vector<std::unique_ptr<CheckingStrategy>>& GetCheckingStrategies() { return checkingStrategies; }
private:
    std::unique_ptr<AlertManager> alertManager{};
    std::unique_ptr<AlertMediator> alertMediator{};
    std::vector<std::unique_ptr<ComponentData>> components{};
    std::vector<std::unique_ptr<EventMediator>> eventMediators{};
    std::vector<std::unique_ptr<CheckingStrategy>> checkingStrategies{};

};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTMONITOR_H
