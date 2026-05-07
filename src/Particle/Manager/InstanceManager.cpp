//
//  InstanceManager.cpp
//  quat-cube
//
//  Created by Nathan on 5/6/26.
//

#include "InstanceManager.hpp"

#include <cassert>

namespace particle_system {

TManagerID
InstanceManager::add_instance(const InstanceMetaData& metaData) {
    if (m_nextInstanceId == c_invalidManagerID) {
        assert(0); // max instances reached
        return c_invalidManagerID;
    }
    
    uint32_t index = add_id(m_nextInstanceId);
    if (index == c_invalidManagerID) { return c_invalidManagerID; }
    
    assert(index <= m_metas.size());
    if (index == m_metas.size()) {
        m_metas.push_back(metaData);
    }
    else {
        m_metas[index] = metaData;
    }
    
    return m_nextInstanceId++;
}

} // namespace particle_system
