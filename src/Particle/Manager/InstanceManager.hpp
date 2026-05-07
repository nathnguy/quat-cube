//
//  InstanceManager.hpp
//  quat-cube
//
//  Created by Nathan on 5/6/26.
//

#pragma once

#include "Particle/InstanceMetaData.hpp"
#include "Particle/Manager/IDManager.hpp"
#include <vector>

namespace particle_system {

class InstanceManager : public IDManager {
public:
    [[nodiscard]] TManagerID add_instance(const InstanceMetaData& metaData);
    
private:
    TManagerID m_nextInstanceId{ 0 };
    std::vector<InstanceMetaData> m_metas;
};

} // namespace particle_system
