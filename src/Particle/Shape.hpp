//
//  Shape.hpp
//  quat-cube
//
//  Created by Nathan on 5/6/26.
//

#pragma once

#include "Vector3D.hpp"
#include <array>
#include <cstdint>  // uint32_t

namespace particle_system {

template<uint32_t NumVertices>
struct Shape {
    std::array<Vector3D, NumVertices> m_vertices;
};

enum class eCubeVertex {
    TopLeftFront,
    BottomLeftFront,
    BottomRightFront,
    TopRightFront,
    TopLeftBack,
    BottomLeftBack,
    BottomRightBack,
    TopRightBack,
    
    NumVertices
};

static inline constexpr uint32_t c_numCubeVertices{ static_cast<uint32_t>(eCubeVertex::NumVertices) };
using TCube = Shape<c_numCubeVertices>;

} // namespace particle_system
