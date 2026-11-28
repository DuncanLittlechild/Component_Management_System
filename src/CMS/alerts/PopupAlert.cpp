#include "PopupAlert.h"

#include "CMS/checking_strategy/MaintenancePriority.h"
#include <cassert>

void PopupAlert::ForwardMaintenanceAlert(const AlertData& outcome)
{
    #if PRODUCTION_BUILD == 0
        alertSent = true;
        alertCount += 1;
    #else
        assert(false&&"No implementation of PopupAlert::ForwardMaintenanceAlert");
    #endif
}

// Popup alerts should be used for outcomes of priority MIN and above
bool PopupAlert::ShouldEmit(const AlertData& outcome)
{
    if(outcome.priority >= MaintenancePriority::ROUTINE)
        return true;
    else
        return false;
}