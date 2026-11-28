#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_MAINTENANCERECORDER_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_MAINTENANCERECORDER_H
#include "AlertMediator.h"
#include "CMS/alerts/AlertManager.h"
#include <stdexcept>

class MaintenanceAlertMediator : public AlertMediator {
public:
    void RecordAlert(const AlertData& data) override  { if(alertManager) alertManager->ProcessAlertData(data);  else throw std::runtime_error("MaintenanceAlertMediator.alertManager is null"); }
    void SetAlertManager(AlertManager* aManager) { alertManager = aManager; }
private:
    AlertManager* alertManager{nullptr};
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_MAINTENANCERECORDER_H