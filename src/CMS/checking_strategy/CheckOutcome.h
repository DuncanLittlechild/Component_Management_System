#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKOUTCOME_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKOUTCOME_H

#include <string>
#include "CMS/checking_strategy/MaintenancePriority.h"
/*
Records data about the outcome of a check to be passed to the alert system
*/
class CheckOutcome {
public:
    CheckOutcome() = delete;
    CheckOutcome(
        bool g_maintenanceNeeded,
        MaintenancePriority g_priority,
        const std::string g_message
    )
        : maintenanceNeeded{g_maintenanceNeeded}
        , priority{g_priority}
        , message {g_message}
    {}
    const bool maintenanceNeeded;
    const MaintenancePriority priority;
    const std::string message;
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_CHECKOUTCOME_H
