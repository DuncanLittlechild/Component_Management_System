#include "LandingGearComponentData.h"
#include "CMS/checking_strategy/CheckingStrategy.h"
#include "../event_recorder/EventRecorder.h"
#include <stdexcept>

namespace LandingGear {
constexpr float kTransitTimeS = 8.0f; // full travel, up -> down or down -> up
 
    // transitProgress is a physical position: 0 = fully up, 1 = fully down.
    // That means a reversed command mid-transit simply runs the other way from
    // wherever the gear currently is.
    
    bool Data::TryExtend()
    {
        if (state != UP) return false;
        state = EXTENDING;
        transitProgress = 0.0f;
        return true;
    }
    
    bool Data::TryRetract()
    {
        if (state != DOWN || weightOnWheels) return false;
        state = RETRACTING;
        transitProgress = 0.0f;
        return true;
    }
    
    // s = elapsed time since the last update, in seconds.
    void Data::Update(float s)
    {
        if (state != EXTENDING && state != RETRACTING) return;
        
        transitProgress += s;
        if (transitProgress < kTransitTimeS) return;
    
        state = (state == EXTENDING) ? DOWN : UP;
        transitProgress = 0.0f;
        if (eventRecorder) 
        {
            eventRecorder->AddStressEvent({GetName(), 1.0});
            eventRecorder->CycleComplete();
        }
    }
} // namespace
