#include "MaintenanceEventMediator.h"
#include "CMS/alerts/AlertManager.h"
#include "CMS/checking_strategy/MaintenancePriority.h"
#include "EventMediator.h"

void MaintenanceEventMediator::CycleComplete()
{
    checkingStrategy->AddStressCycle({stressEvents[0].source, currentCycleMaxStress, currentCycleMinStress});
    stressEvents.clear();
    currentCycleMinStress = 0.0;
    currentCycleMaxStress = 0.0;
}

void MaintenanceEventMediator::AddStressEvent(const StressEventData& data)
{
    stressEvents.push_back(data);
    if(data.stress < currentCycleMinStress)
        currentCycleMinStress = data.stress;
    else if (data.stress > currentCycleMaxStress)
        currentCycleMaxStress = data.stress;
}