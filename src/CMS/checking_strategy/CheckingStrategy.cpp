#include "CheckingStrategy.h"
#include <cassert>
#include <stdexcept>

MaintenancePriority::Type CheckingStrategy::GetPriorityFromDFactor(double dFactor)
{
    MaintenancePriority::Type actualPriority{MaintenancePriority::PRIORITY_MIN};
    MaintenancePriority::Type loopPriority{MaintenancePriority::PRIORITY_MIN};

    for(auto i {1uz}; i < maintenanceThreshold->size(); ++i)
    {
        loopPriority = static_cast<MaintenancePriority::Type>(i);
        if(dFactor < (*maintenanceThreshold)[i])
        {
            break;
        }
        actualPriority = loopPriority;
    }
    if(dFactor > *(maintenanceThreshold->end() - 1))
    {
        actualPriority = MaintenancePriority::PRIORITY_MAX;
    }
    return actualPriority;
}
