#include "FuelPumpComponentData.h"


// Anonymous namespace used to create local scope for variables
// Specific values provided by claude, to act as temporary stubs
// Material assumed to be aluminium alloy
namespace FuelPump {
    void Data::Update(float s)
    {
        // STUB FOR TESTING
        if(!isOn && state==RUNNING)
        {
            if(eventMediator)
            {
                eventMediator->CycleComplete();
            }
            state = OFF;
            outputPressure = 0.0f;
        }
        else if (isOn)
        {
            state = RUNNING;
            outputPressure += s;
            eventMediator->AddStressEvent({"Fuel Pump", outputPressure});
        }
    }
} // namespace
