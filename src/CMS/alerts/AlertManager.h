#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_ALERTMANAGER_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_ALERTMANAGER_H
#include <memory>
#include <vector>
#include <deque>
#include "CMS/alerts/Alert.h"
#include "AlertData.h"
#include "CMS/alerts/AlertData.h"

class AlertRecorder {
public:
    void                    RecordAlert(const AlertData& data)  { alertQueue.push_back(data); }
    std::deque<AlertData>&  GetAlertQueue()                     { return alertQueue; }
private:
    std::deque<AlertData> alertQueue{};
};

class AlertManager {
public:
    AlertManager(std::vector<std::unique_ptr<Alert>>& g_alerts)
        : alerts {std::move(g_alerts)}
    {}

    // Static method used to create alert container to allow 
    // alert container to own the list of alert types.
    static std::unique_ptr<AlertManager> Factory();

    // Iterates over alert queue and sends them to the appropriate 
    // alerts
    void ProcessAlertData(AlertRecorder&);

private:
    std::vector<std::unique_ptr<Alert>> alerts{};
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_ALERTMANAGER_H
