//
//  ParticleSystem.hpp
//  quat-cube
//
//  Created by Nathan on 5/6/26.
//

#pragma once

struct SDL_Renderer;
class Camera;

namespace particle_system {

void add_cube();
void draw_cubes(SDL_Renderer* pRenderer, const Camera& camera);
    
} // namespace particle_system
