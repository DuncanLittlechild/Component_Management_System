#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_STRESSDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_STRESSDATA_H
/*
Stores data about all stress events which a component
has experienced
*/
#include "CMS/checking_strategy/MaintenancePriority.h"
#include "CMS/components/ComponentMaterialData.h"
#include "../event_recorder/EventRecorder.h"
#include "StressLevel.h"
#include <memory>
#include "../alerts/AlertData.h"
#include "CMS/checking_strategy/CheckingStrategy.h"


constexpr std::array<double, MaintenancePriority::PRIORITY_COUNT> STRESSMAINTENANCETHRESHOLD {{
    0.0,
    0.6,
    0.7,
    0.8, 
    0.9,
    1.0
}};


class StressStrategy : public CheckingStrategy {
public:
    void AddStressCycle(const CycleEventData&) override;
    void PopulateMaterialDataFields(const ComponentMaterialData&) override;

    const StressCycleMap& GetMaxCyclesPerStressLevel() { return maxCyclesPerStressLevel; }
    StressCycleMap& GetStressEvents() { return stressEvents; }
private:
    // Lookup table which converts StressLevel to a 
    // level of stress in Pa. The value records the 
    // lower bound of the stress level which is its 
    // key 
    StressPressureMap stressLevelToStressPa;
    // The maximum number of cycles a component can 
    // undergo at a particular stress level without 
    // suffering catastrophic failure.
    StressCycleMap maxCyclesPerStressLevel;
    // Count of stress events at specific stress levels.
    StressCycleMap stressEvents {};
};
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_STRESSDATA_H
