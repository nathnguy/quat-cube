//
//  main.cpp
//  quat-cube
//
//  Created by Nathan on 5/23/23.
//

#include <SDL.h>
#include <SDL_image.h>
#include "Cube.hpp"
#include "Camera.hpp"
#include "Particle/ParticleSystem.hpp" // particle_system
#include "Vector3D.hpp"

using namespace quat_cube;

static constexpr int c_numAxes{ 4 };

void render(SDL_Renderer*, const Cube&);
void handleKeyPress(SDL_KeyboardEvent* key, bool rotatingAxes[c_numAxes], float& camVelocity);
void handleKeyRelease(SDL_KeyboardEvent* key, bool rotatingAxes[c_numAxes], float& camVelocity);
void keyRotate(Cube& cube, bool rotatingAxes[c_numAxes]);

static Camera s_camera;

int main(int argc, const char * argv[]) {
    
    constexpr int FPS{ 60 };
    constexpr int FRAME_DELAY{ 1000 / FPS };
    
    Uint32 frameStart;
    int frameTime;
    
    // Init video subsystem. Return 1 on error.
    if (SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) { return 1; }

    // Create window
    SDL_Window* window = SDL_CreateWindow("quat-cube", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          Camera::WINDOW_WIDTH, Camera::WINDOW_HEIGHT, 0);
    if (window == nullptr) { return 1; }
    
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);
    
    Cube cube(200, 0, 0, 0);
    cube.rotate(c_vecAxisY, 0.785398f);
    cube.rotate(c_vecAxisX, 0.6245f);
//    cube.rotate(Vector3D(0, 0, 1), 0.785398f);
    
    particle_system::add_cube();
    
    bool rotatingAxes[] = {false, false, false, false};
    float camVelocity = 0.0f;

    // Loop forever to stop window from closing right away.
    bool running = true;
    while (running) {
        frameStart = SDL_GetTicks();
        
        // We'll poll for events here. Catch the quit event.
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch(event.type) {
                case SDL_QUIT:
                    running = false;
                    break;
                case SDL_KEYDOWN:
                    handleKeyPress(&event.key, rotatingAxes, camVelocity);
                    break;
                case SDL_KEYUP:
                    handleKeyRelease(&event.key, rotatingAxes, camVelocity);
                    break;
                default:
                    break;
                    
            }
        }
        
        keyRotate(cube, rotatingAxes);
        
        // zoom in/out camera
        s_camera.position.z += camVelocity;
        
        render(renderer, cube);
        
        frameTime = SDL_GetTicks() - frameStart;
        
        if (FRAME_DELAY > frameTime) {
            SDL_Delay(FRAME_DELAY - frameTime);
        }
    }

    // Cleanup
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);

    // Done!
    return 0;
}

void render(SDL_Renderer* renderer, const Cube& cube) {
    SDL_RenderClear(renderer);
    
    SDL_SetRenderDrawColor(renderer, 100, 189, 124, 255);
    
    cube.draw(renderer, s_camera);
    particle_system::draw_cubes(renderer, s_camera);
    
    // set background color
    SDL_SetRenderDrawColor(renderer, 135, 135, 135, 255);
    
    SDL_RenderPresent(renderer);
}

void handleKeyPress(SDL_KeyboardEvent* key, bool rotatingAxes[c_numAxes], float& camVelocity) {
    switch(key->keysym.sym) {
        case SDLK_w:
            rotatingAxes[0] = true;
            break;
        case SDLK_a:
            rotatingAxes[1] = true;
            break;
        case SDLK_s:
            rotatingAxes[2] = true;
            break;
        case SDLK_d:
            rotatingAxes[3] = true;
            break;
        case SDLK_i:
            if (camVelocity < Camera::ZOOM_SPEED) {
                camVelocity += Camera::ZOOM_SPEED;
            }
            break;
        case SDLK_o:
            if (camVelocity > -Camera::ZOOM_SPEED) {
                camVelocity -= Camera::ZOOM_SPEED;
            }
            break;
        default:
            break;
    }
}

void handleKeyRelease(SDL_KeyboardEvent* key, bool rotatingAxes[c_numAxes], float& camVelocity) {
    switch(key->keysym.sym) {
        case SDLK_w:
            rotatingAxes[0] = false;
            break;
        case SDLK_a:
            rotatingAxes[1] = false;
            break;
        case SDLK_s:
            rotatingAxes[2] = false;
            break;
        case SDLK_d:
            rotatingAxes[3] = false;
            break;
        case SDLK_i:
            if (camVelocity >= Camera::ZOOM_SPEED) {
                camVelocity -= Camera::ZOOM_SPEED;
            }
            break;
        case SDLK_o:
            if (camVelocity <= -Camera::ZOOM_SPEED) {
                camVelocity += Camera::ZOOM_SPEED;
            }
            break;
        default:
            break;
    }
}

void keyRotate(Cube& cube, bool rotatingAxes[c_numAxes]) {
    constexpr Vector3D c_axes[c_numAxes] {
        c_vecAxisX.scale(-1.0f), // w
        c_vecAxisY, // a
        c_vecAxisX, // s
        c_vecAxisY.scale(-1.0)  // d
    };

    for (int i = 0; i < c_numAxes; ++i) {
        if (rotatingAxes[i]) {
            cube.rotate(c_axes[i], 0.03f);
        }
    }
}
