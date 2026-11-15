#include "Crack.h"
#include <cmath>
#include <numbers>

void Crack::NewObservation(double sizeMm, std::optional<double> g_geometryFactor)
{
    lastLengthObservedMm = sizeMm;
    if(g_geometryFactor)
    {
        geometryFactor = g_geometryFactor.value();
    }
}

// STUB: will eventually use the paris law to estimate crack growth
void Crack::UpdateCycle(double minStress, double maxStress, double c, double m)
{
    estimatedLengthMm += maxStress;
}