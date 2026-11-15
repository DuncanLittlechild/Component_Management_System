#include "CrackStrategy.h"
#include "CMS/checking_strategy/MaintenancePriority.h"
#include "CMS/components/ComponentMaterialData.h"
#include "../event_recorder/EventRecorder.h"


void CrackStrategy::AddCrack(double geometryFactor, double lengthMm)
{
    cracks.emplace_back(geometryFactor, lengthMm);
}

void CrackStrategy::AddStressCycle(const CycleEventData& sEvent)
{
    std::vector<double> maintenanceNeeded{};
    double newMaxDamage{0.0};
    for (auto& crack : cracks)
    {
        crack.UpdateCycle(sEvent.stressMin, sEvent.stressMax, c, m);
        double crackDFactor {crack.GetEstimatedSize()/criticalCrackSizeMm};
        if (crackDFactor >= GetMaintenanceThreshold()[0])
        {
            maintenanceNeeded.push_back(crackDFactor);
        }
        if(crackDFactor > newMaxDamage)
        {
            newMaxDamage = crackDFactor;
        }
    }
    SetDamageFactor(newMaxDamage);

    // If some crack size shows that maintenance is needed, find the highest priority of all cracks that require some maintenance
    if(!maintenanceNeeded.empty() && GetAlertRecorder())
    {
        MaintenancePriority::Type maxPriority{MaintenancePriority::PRIORITY_MIN};
        for(auto& dFactor : maintenanceNeeded)
        {
            MaintenancePriority::Type actualPriority{GetPriorityFromDFactor(dFactor)};
            if(actualPriority > maxPriority)
            {
                maxPriority = actualPriority;
            }
        }

        GetAlertRecorder()->RecordAlert({maxPriority, sEvent.source});
    }
}

void CrackStrategy::PopulateMaterialDataFields(const ComponentMaterialData& mData)
{
    criticalCrackSizeMm = mData.criticalCrackSizeMm;
    defaultMinCrackSizeMm = mData.minCrackSizeMm;
    c = mData.c;
    m = mData.m;
    AddCrack(1.0, defaultMinCrackSizeMm);
    SetMaintenanceThreshold(CRACKMAINTENANCETHRESHOLD);
}