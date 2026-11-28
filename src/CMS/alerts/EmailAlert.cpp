#include "EmailAlert.h"
#include "CMS/checking_strategy/MaintenancePriority.h"
#include <cassert>

void EmailAlert::ForwardMaintenanceAlert(const AlertData& outcome)
{
    #if PRODUCTION_BUILD == 0
        alertSent = true;
        alertCount += 1;
    #else
        assert(false&&"No implementation of EmailAlert::ForwardMaintenanceAlert");
    #endif
}

// Email alerts should be used for outcomes of priority MED and above
bool EmailAlert::ShouldEmit(const AlertData& outcome)
{
    if(outcome.priority >= MaintenancePriority::MED)
        return true;
    else
        return false;
}
