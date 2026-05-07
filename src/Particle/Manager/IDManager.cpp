//
//  IDManager.cpp
//  quat-cube
//
//  Created by Nathan on 5/6/26.
//

#include "IDManager.hpp"

#include <algorithm> // std::find, std::swap
#include <cassert>
#include <iterator> // std::distance

namespace particle_system {

uint32_t
IDManager::add_id(TManagerID id) {
    if (m_numIds == c_invalidManagerIndex) {
        assert(0); // ran out of ids
        return c_invalidManagerIndex;
    }
    
    assert(m_numIds <= m_ids.size());
    if (m_numIds < m_ids.size()) {
        m_ids[m_numIds++] = id;
        return m_numIds - 1;
    }
    
    m_numIds++;
    m_ids.push_back(id);
    return m_numIds - 1;
}

IDManager::RemoveIdRetVal
IDManager::remove_id(TManagerID id) {
    if (m_numIds == 0) { return {}; }
    
    uint32_t index = get_id_index(id);
    if (index == c_invalidManagerIndex) { return {}; }
    
    m_numIds--;
    if (index < m_numIds) {
        std::swap(m_ids[index], m_ids[m_numIds]);
        return {.indexRemoved = index, .indexReplaced = m_numIds };
    }
    
    return {};
}

uint32_t
IDManager::get_id_index(TManagerID id) const {
    const auto& it = std::find(m_ids.begin(), m_ids.begin() + m_numIds, id);
    return it == m_ids.end() ? c_invalidManagerIndex
        : static_cast<uint32_t>(std::distance(m_ids.begin(), it));
}

} // namespace particle_system
