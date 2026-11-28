#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_MAINTENANCEDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_MAINTENANCEDATA_H

/*
Tracks crack grwoth and stress accumulation for a 
component
*/
#include <vector>
#include "CMS/checking_strategy/CheckingStrategy.h"
#include "EventMediator.h"
class MaintenanceEventMediator : public EventMediator {
public:
    // Registers that the owning component has completed a work cycle
    void CycleComplete() override;
    // Adds a stress event of pa pascals
    void AddStressEvent(const StressEventData&) override;

    std::vector<StressEventData>& GetStressEvents() { return stressEvents; };

    void SetCheckingStrategy(CheckingStrategy* cStrat) { checkingStrategy = cStrat; }
    CheckingStrategy* GetCheckingStrategy() { return checkingStrategy; }

    float GetMinStress() { return currentCycleMinStress; }
    float GetMaxStress() { return currentCycleMaxStress; }

private:
    std::vector<StressEventData> stressEvents{};
    float currentCycleMaxStress{0.0f};
    float currentCycleMinStress {0.0f};
    CheckingStrategy* checkingStrategy{nullptr};
};
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_MAINTENANCEDATA_H
