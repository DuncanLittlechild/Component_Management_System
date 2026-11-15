#include "ComponentMonitor.h"

void ComponentMonitor::Update(float s)
{
    for (auto i {0uz}; i < components.size(); ++i)
    {
        components[i]->Update(s);
    }
    alertManager->ProcessAlertData(*alertRecorder.get());
}
