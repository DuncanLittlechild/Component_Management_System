#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_EMAILALERT_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_EMAILALERT_H

#include "Alert.h"
#include "CMS/checking_strategy/CheckOutcome.h"
class EmailAlert : public Alert {
public:
    void EmitMaintenanceAlert(CheckOutcome*) override;
private:
    bool ShouldEmit(CheckOutcome*) override;
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_EMAILALERT_H
