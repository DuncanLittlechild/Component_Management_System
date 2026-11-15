#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_CRACK_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_CRACK_H
#include <optional>
/*
Stores data about an individual crack in the component.
The data contained here should alloiw the relevnt
strategy to determine if maintenance is needed and
how urgently it is required.
*/


class Crack {
public:
    Crack() = delete;
    Crack(double g_geometryFactor, double sizeMm)
        : geometryFactor{g_geometryFactor}
        , lastLengthObservedMm{sizeMm}
        , estimatedLengthMm{lastLengthObservedMm}
    {}


    // Records a new crack observation. sizeMm is the
    // crack's size in mM, and g_geometryFactor is the new geometry 
    // factor if the crack's shape has changed. By default, this is 
    // nullopt, which will result in no change to the cracks geoetry 
    // factor.
    void NewObservation(double sizeMm, std::optional<double> g_geometryFactor = std::nullopt);

    // Updates cracks when cycle complete
    void UpdateCycle(double minStress, double maxStress, double c, double m);

    double GetLastLengthObserved() { return lastLengthObservedMm; }
    double GetEstimatedSize() { return estimatedLengthMm; }

private:
    // Factor based on geometric properties of the shape
    // must be determined by observation and can vary
    double geometryFactor{};
    double lastLengthObservedMm {};
    double estimatedLengthMm{};
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_CRACK_H
