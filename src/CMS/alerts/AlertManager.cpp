#include "AlertManager.h"
#include "CMS/alerts/PopupAlert.h"
#include "CMS/alerts/EmailAlert.h"
#include <cassert>
#include <memory>


// When creating a new alert, add it to this function
std::unique_ptr<AlertManager> AlertManager::Factory()
{
    std::vector<std::unique_ptr<Alert>> alerts{};

    alerts.emplace_back(std::make_unique<PopupAlert>());
    alerts.emplace_back(std::make_unique<EmailAlert>());
    return std::make_unique<AlertManager>(alerts);
}

void AlertManager::ProcessAlertData(const AlertData& data)
{
    for(auto& alertType : alerts)
    {
        alertType->CheckAndForwardMaintenanceAlert(data);
    }
}
