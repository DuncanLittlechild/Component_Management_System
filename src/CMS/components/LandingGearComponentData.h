#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_LANDINGGEARCOMPONENTDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_LANDINGGEARCOMPONENTDATA_H

#include "CMS/checking_strategy/CheckingStrategy.h"
#include "CMS/components/ComponentMaterialData.h"
#include "../event_recorder/EventRecorder.h"
#include "ComponentData.h"
// Material and specific data for landing gear component
// TODO: change these to more accurately model the actual landing 
// gear
namespace LandingGear {
    // Material data for maintenance alerts
    constexpr ComponentMaterialData materialData {
        .levelToPa = {{
            1.0, // MIN
            2.0, // LOW
            3.0, // MED
            4.0, // HIGH
            5.0  // CRITICAL
        }},
        .maxCycles = {{
            16, // MIN
            8,  // LOW
            4,  // MED
            2,  // HIGH
            1    // CRITICAL
        }},
        .criticalCrackSizeMm = 8.0,
        .minCrackSizeMm = 1.0,
        .c = 1.0,
        .m = 1.0
    };
    
    class Data : public ComponentData {
    public:
        Data()
        {
            SetMaterialData(&materialData);
        }
        bool TryExtend();
        bool TryRetract();

        void Update(float s) override;
        
        void SetWeightOnWheels(bool w) { weightOnWheels = w; }

        const std::string GetName() override { return "Landing Gear"; }

    private:
        enum State {
            DOWN,
            UP,
            RETRACTING,
            EXTENDING
        } state{DOWN};

        float transitProgress{0.0f};
        bool weightOnWheels{false};
    };
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_LANDINGGEARCOMPONENTDATA_H
