#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_ALERTCONTAINER_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_ALERTCONTAINER_H
#include <memory>
#include <vector>
#include "CMS/alerts/Alert.h"
#include "CMS/alerts/PopupAlert.h"
#include "CMS/checking_strategy/CheckOutcome.h"

template <class... Ts>
std::vector<std::unique_ptr<Alert>> MakeAlertList()
{
    std::vector<std::unique_ptr<Alert>> alerts;
    (alerts.push_back(std::make_unique<Ts>()), ...);
    return alerts;
} 

class AlertContainer {
public:
    AlertContainer(std::vector<std::unique_ptr<Alert>>& g_alerts)
        : alerts {std::move(g_alerts)}
    {}
    void EmitMaintenanceAlerts(std::unique_ptr<CheckOutcome>);
    // both updates all time values in alerthistory
    // and checks to see if any need resending
    void Update(int h);

private:
    // If alerts need repeating, sends them out
    void ReemitMaintenanceAlerts(std::vector<CheckOutcome*>);

    std::vector<std::unique_ptr<Alert>> alerts{};
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_ALERTCONTAINER_H
