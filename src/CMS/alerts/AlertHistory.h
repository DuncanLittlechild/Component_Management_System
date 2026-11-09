#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_ALERTHISTORY_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_ALERTHISTORY_H

#include "CMS/checking_strategy/CheckOutcome.h"
#include <vector>
class AlertHistory {
public:
    void UpdateTimesH(int h);
    void RemoveIfTimedOut();
    std::vector<CheckOutcome*> CheckForResend();
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_ALERTHISTORY_H
