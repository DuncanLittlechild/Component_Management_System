#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_EMAILALERT_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_EMAILALERT_H

#include "Alert.h"
#include "AlertData.h"
class EmailAlert : public Alert {
public:
    void ForwardMaintenanceAlert(const AlertData&) override;
    
private:
    bool ShouldEmit(const AlertData&) override;
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_EMAILALERT_H
