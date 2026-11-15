#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_POPUPALERT_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_POPUPALERT_H
#include "Alert.h"
#include "AlertData.h"
class PopupAlert : public Alert {
public:
    PopupAlert() = default;
    void EmitMaintenanceAlert(const AlertData&) override;
private:
    bool ShouldEmit(const AlertData&) override;
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_POPUPALERT_H