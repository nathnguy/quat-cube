//
//  ParticleSystem.cpp
//  quat-cube
//
//  Created by Nathan on 5/6/26.
//

#include "ParticleSystem.hpp"

#include "Camera.hpp"
#include "Particle/Manager/InstanceManager.hpp"
#include "Particle/Manager/ShapeManager.hpp"
#include "Particle/Shape.hpp" // TCube, eCubeVertex
#include "SDL_render.h" // SDL_SetRenderDrawColor, SDL_RenderDrawLine
#include "Vector3D.hpp"
#include <array>
#include <cassert>
#include <cstdint> // uint32_t, uint8_t

namespace particle_system {

static InstanceManager s_instanceManager;
static ShapeManager s_shapeManager;

void add_cube() {
    static constexpr float c_defaultLength{ 10.0f };
    TManagerID id = s_instanceManager.add_instance({.m_name = "cube"});
    s_shapeManager.add_cube(id, c_defaultLength);
}

void draw_cubes(SDL_Renderer* pRenderer, const Camera& camera) {
    static constexpr std::array<uint8_t, 4> c_defaultColor{
        255, 0, 0, 255
    };
    
    SDL_SetRenderDrawColor(
        pRenderer,
        c_defaultColor[0],
        c_defaultColor[1],
        c_defaultColor[2],
        c_defaultColor[3]);
    
    static constexpr std::array c_drawOrder{
        // front
        eCubeVertex::TopLeftFront,
        eCubeVertex::BottomLeftFront,
        eCubeVertex::BottomRightFront,
        eCubeVertex::TopRightFront,
        eCubeVertex::TopLeftFront,
        // left
        eCubeVertex::TopLeftBack,
        eCubeVertex::BottomLeftBack,
        eCubeVertex::BottomLeftFront,
        // reset
        eCubeVertex::NumVertices,
        // bottom
        eCubeVertex::BottomLeftBack,
        eCubeVertex::BottomRightBack,
        eCubeVertex::BottomRightFront,
        // reset
        eCubeVertex::NumVertices,
        // top
        eCubeVertex::TopLeftBack,
        eCubeVertex::TopRightBack,
        eCubeVertex::TopRightFront,
        // skip
        eCubeVertex::NumVertices,
        // right
        eCubeVertex::BottomRightBack,
        eCubeVertex::TopRightBack
    };
    
    for (uint32_t i = 0; i < s_shapeManager.size(); i++) {
        const TCube* pCube = s_shapeManager.get_cube_at(i);
        if (pCube == nullptr) { assert(0); return; }
        
        uint32_t prevDrawVertex = 0;
        uint32_t currDrawVertex = 1;
        while (currDrawVertex < c_drawOrder.size()) {
            uint32_t index1 = static_cast<uint32_t>(c_drawOrder[prevDrawVertex]);
            uint32_t index2 = static_cast<uint32_t>(c_drawOrder[currDrawVertex]);
            Vector3D p1 = camera.get_screen_location(pCube->m_vertices[index1]);
            Vector3D p2 = camera.get_screen_location(pCube->m_vertices[index2]);
            if (p1.z > 0.0f && p2.z > 0.0f) {
                SDL_RenderDrawLine(pRenderer,
                                   p1.x, p1.y,
                                   p2.x, p2.y);
            }
            
            prevDrawVertex++;
            currDrawVertex++;
            if (currDrawVertex < c_drawOrder.size()
                && c_drawOrder[currDrawVertex] == eCubeVertex::NumVertices) {
                // cannot draw new line from this point, so skip to another vertex
                prevDrawVertex += 2;
                currDrawVertex += 2;
            }
        }
    }
}

} // namespace particle_system
