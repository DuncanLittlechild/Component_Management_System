#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_POPUPALERT_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_POPUPALERT_H
#include "Alert.h"
#include "CMS/checking_strategy/CheckOutcome.h"
class PopupAlert : public Alert {
public:
    PopupAlert() = default;
    void EmitMaintenanceAlert(CheckOutcome*) override;
private:
    bool ShouldEmit(CheckOutcome*) override;
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_POPUPALERT_H