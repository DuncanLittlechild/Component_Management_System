#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_FUELPUMPCOMPONENTDATA_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_FUELPUMPCOMPONENTDATA_H

#include "../checking_strategy/StressLevel.h"
#include "ComponentData.h"
#include "CMS/components/ComponentMaterialData.h"
// TODO: change these to more accurately model the actual fuel pump

namespace FuelPump {
    // Material data for maintenance alerts
    constexpr ComponentMaterialData materialData {
        {{
            1.0, // MIN
            2.0, // LOW
            3.0, // MED
            4.0, // HIGH
            5.0  // CRITICAL
        }},
        {{
            16, // MIN
            8,  // LOW
            4,  // MED
            2,  // HIGH
            1    // CRITICAL
        }},
        8.0,
        1.0,
        1.0,
        1.0
    };

    class Data : public ComponentData {
    public:
        Data()
        {
            SetMaterialData(&materialData);
        }
        void Update(float s) override;

        void SetOn(bool on) { isOn = on; }
        bool GetOn() { return isOn; }

        float GetOutputPressure() { return outputPressure; }

        const std::string& GetName() override { return "Fuel Pump"; }

    private:
        enum State {
            OFF,
            RUNNING
        } state{OFF};

        float outputPressure{0.0f};
        bool isOn{false};
    };
}
#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_FUELPUMPCOMPONENTDATA_H
