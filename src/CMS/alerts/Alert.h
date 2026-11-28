#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_ALERT_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_ALERT_H

#include "AlertData.h"

class Alert {
public:
    virtual ~Alert() = default;
    virtual void ForwardMaintenanceAlert(const AlertData&) = 0;
    void CheckAndForwardMaintenanceAlert(const AlertData& data) {if(ShouldEmit(data)) ForwardMaintenanceAlert(data); }

#if PRODUCTION_BUILD == 0
    bool alertSent {false};
    int alertCount {0};
#endif

protected:
    virtual bool ShouldEmit(const AlertData&) = 0;
};
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_ALERT_H
