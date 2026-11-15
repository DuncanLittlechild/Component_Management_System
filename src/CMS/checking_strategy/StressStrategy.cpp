#include "StressStrategy.h"
#include "../alerts/AlertData.h"
#include "CMS/alerts/AlertManager.h"
#include "CMS/checking_strategy/MaintenancePriority.h"
#include "CMS/components/ComponentID.h"
#include "CMS/components/ComponentMaterialData.h"
#include "../event_recorder/EventRecorder.h"
#include "StressLevel.h"
#include <memory>
#include <sstream>
#include <stdexcept>

void StressStrategy::AddStressCycle(const CycleEventData& sEvent)
{
    StressLevel::Type prevLvl{StressLevel::MIN_STRESSLEVEL};
    StressLevel::Type currentLvl{};
    bool stressAssigned {false};
    for(auto i {0uz}; i < StressLevel::STRESSLEVEL_COUNT; ++i)
    {
        currentLvl = static_cast<StressLevel::Type>(i);
        if (sEvent.stressMax < stressLevelToStressPa[i])
        {
            stressAssigned = true;
            currentLvl = prevLvl;
            break;
        }
    }
    if(!stressAssigned)
    {
        currentLvl = StressLevel::MAX_STRESSLEVEL;
    }

    stressEvents[currentLvl] += 1;
    double newDamage {0.0};
    // Update totalDamage
    for (auto i {0uz}; i < StressLevel::STRESSLEVEL_COUNT; ++i)
    {
        newDamage += static_cast<double>(stressEvents[i])/ static_cast<double>(maxCyclesPerStressLevel[i]);
    }
    SetDamageFactor(newDamage);

    if(newDamage >= GetMaintenanceThreshold()[MaintenancePriority::PRIORITY_MIN] && GetAlertRecorder())
    {
        GetAlertRecorder()->RecordAlert({GetPriorityFromDFactor(newDamage), sEvent.source});
        
    }
}

void StressStrategy::PopulateMaterialDataFields(const ComponentMaterialData& mData)
{
    stressLevelToStressPa = mData.levelToPa;
    maxCyclesPerStressLevel = mData.maxCycles;
    SetMaintenanceThreshold(STRESSMAINTENANCETHRESHOLD);
}