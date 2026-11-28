#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_ALERTRECORDER_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_ALERTRECORDER_H
#include "CMS/alerts/AlertData.h"

class AlertMediator {
public:
    virtual void RecordAlert(const AlertData& data) = 0;
};
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_ALERTRECORDER_H