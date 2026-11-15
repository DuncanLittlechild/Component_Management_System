#include "FuelPumpComponentData.h"


// Anonymous namespace used to create local scope for variables
// Specific values provided by claude, to act as temporary stubs
// Material assumed to be aluminium alloy
namespace FuelPump {

    // TODO: tune these to the pump being modelled.
    constexpr float kMaxFlowRateLpm      = 40.0f;   // litres per minute at full speed
    constexpr float kRatedPressureKPa    = 300.0f;  // output pressure at full flow
    constexpr float kSpinUpTimeS         = 2.0f;    // 0 -> full flow
    constexpr float kSpinDownTimeS       = 1.0f;    // full flow -> 0
    
    constexpr float kAmbientTempC        = 20.0f;
    constexpr float kRunningTempC        = 60.0f;   // steady-state temp while running
    constexpr float kThermalTimeConstS   = 30.0f;   // how quickly temp moves toward target
    constexpr float kStallTempC          = 110.0f;  // overheat -> STALLED
    constexpr float kRestartTempC        = 50.0f;   // must cool below this to reset
    
    // Move `current` toward `target` by at most `maxDelta`.
    float Approach(float current, float target, float maxDelta)
    {
        if (current < target) return std::min(current + maxDelta, target);
        return std::max(current - maxDelta, target);
    }
    
    void Data::Update(float s)
    {
        // STUB FOR TESTING
        if(!isOn && state==RUNNING)
        {
            if(eventRecorder)
            {
                eventRecorder->CycleComplete();
            }
            state = OFF;
            outputPressure = 0.0f;
        }
        else
        {
            outputPressure += s;
            eventRecorder->AddStressEvent({GetName(), outputPressure});
        }
    }
} // namespace
