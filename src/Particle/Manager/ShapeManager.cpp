//
//  ShapeManager.cpp
//  quat-cube
//
//  Created by Nathan on 5/6/26.
//

#include "ShapeManager.hpp"

#include <cassert>

namespace particle_system {

void
ShapeManager::add_cube(TManagerID id, float sideLength) {
    uint32_t index = add_id(id);
    if (index == c_invalidManagerIndex) { return; }
    
    assert(index <= m_cubes.size());
    if (index == m_cubes.size()) {
        m_cubes.emplace_back();
    }
    
    const float halfSideLength = sideLength / 2.0f;
    m_cubes[index].m_vertices[static_cast<int>(eCubeVertex::TopLeftFront)] = Vector3D{ -halfSideLength, -halfSideLength, -halfSideLength };
    m_cubes[index].m_vertices[static_cast<int>(eCubeVertex::BottomLeftFront)] = Vector3D{ -halfSideLength, halfSideLength, -halfSideLength };
    m_cubes[index].m_vertices[static_cast<int>(eCubeVertex::BottomRightFront)] = Vector3D{ halfSideLength, halfSideLength, -halfSideLength };
    m_cubes[index].m_vertices[static_cast<int>(eCubeVertex::TopRightFront)] = Vector3D{ halfSideLength, -halfSideLength, -halfSideLength };
    m_cubes[index].m_vertices[static_cast<int>(eCubeVertex::TopLeftBack)] = Vector3D{ -halfSideLength, -halfSideLength, halfSideLength };
    m_cubes[index].m_vertices[static_cast<int>(eCubeVertex::BottomLeftBack)] = Vector3D{ -halfSideLength, halfSideLength, halfSideLength };
    m_cubes[index].m_vertices[static_cast<int>(eCubeVertex::BottomRightBack)] = Vector3D{ halfSideLength, halfSideLength, halfSideLength };
    m_cubes[index].m_vertices[static_cast<int>(eCubeVertex::TopRightBack)] = Vector3D{ halfSideLength, -halfSideLength, halfSideLength };
}

const TCube*
ShapeManager::get_cube_at(uint32_t index) const {
    return index < m_cubes.size() ? &m_cubes[index] : nullptr;
}

} // namespace particle_system
