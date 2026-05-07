//
//  ShapeManager.hpp
//  quat-cube
//
//  Created by Nathan on 5/6/26.
//

#pragma once

#include "Particle/Manager/IDManager.hpp" // IDManager
#include "Particle/Shape.hpp" // TCube, c_numCubeVertices
#include <cstdint> // uint32_t
#include <vector>

namespace particle_system {

class ShapeManager : public IDManager {
public:
    void add_cube(TManagerID id, float sideLength);
    [[nodiscard]] const TCube* get_cube_at(uint32_t index) const;
    
private:
    std::vector<TCube> m_cubes;
};

} // namespace particle_system
