#ifndef DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTFACTORY_H
#define DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTFACTORY_H

#include "ComponentData.h"
#include <memory>
#include "nlohmann/json.hpp"
using json = nlohmann::json;
/*
Loads components from memory and creates them on the
heap.

Ideally would have additional method for loading 
data in different ways
*/
class ComponentFactory {
public:
    std::unique_ptr<ComponentData> Create(json);
};

#endif // DL_COMPONENT_MANAGEMENT_SYSTEM_COMPONENTFACTORY_H
