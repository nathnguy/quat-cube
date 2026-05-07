//
//  IDManager.hpp
//  quat-cube
//
//  Created by Nathan on 5/6/26.
//

#pragma once

#include <cstdint> // uint32_t
#include <limits> // std::numeric_limits
#include <vector>

namespace particle_system {

using TManagerID = uint32_t;
inline constexpr TManagerID c_invalidManagerID{ std::numeric_limits<TManagerID>::max() };
inline constexpr uint32_t c_invalidManagerIndex{ std::numeric_limits<uint32_t>::max() };

class IDManager {
public:
    IDManager() = default;
    virtual ~IDManager() = default;
    IDManager(const IDManager& other) = default;
    IDManager(IDManager&& other) noexcept = default;
    IDManager& operator=(const IDManager& other) = default;
    IDManager& operator=(IDManager&& other) = default;
    
    uint32_t size() const { return m_numIds; }
    
protected:
    
    // returns index of added ID
    [[nodiscard]] uint32_t add_id(TManagerID id);
    
    struct RemoveIdRetVal {
        uint32_t indexRemoved{ c_invalidManagerIndex };
        uint32_t indexReplaced{ c_invalidManagerIndex };
    };
    [[nodiscard]] RemoveIdRetVal remove_id(TManagerID id);
    
    uint32_t get_id_index(TManagerID id) const;
    
private:
    uint32_t m_numIds;
    std::vector<TManagerID> m_ids;
};

} // namespace particle_system
