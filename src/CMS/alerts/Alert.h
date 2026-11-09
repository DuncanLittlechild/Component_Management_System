#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_ALERT_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_ALERT_H

#include "CMS/checking_strategy/CheckOutcome.h"
#include <memory>

class Alert {
public:
    Alert() = default;
    virtual ~Alert() = default;
    // Emits an alert if ShouldEmit returns true
    virtual void EmitMaintenanceAlert(CheckOutcome*) = 0;
protected:
    // Determines if this type of alert should be 
    // used given the contents of checkoutcome
    virtual bool ShouldEmit(CheckOutcome*);
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_ALERT_H
