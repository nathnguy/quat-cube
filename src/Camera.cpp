//
//  Camera.cpp
//  quat-cube
//
//  Created by Nathan on 5/28/23.
//

#include "Camera.hpp"

Camera::Camera() :
    position{ 0.0f, 0.0f, -350.0f },
    normal{ 0.0f, 0.0f, 1.0f }
{
}

bool Camera::inView(const Vector3D& point) const {
    return this->normal.dot(point.subtract(this->position)) > 0.0f;
}

Vector3D
Camera::get_screen_location(const Vector3D& point) const {
    //    Vector3D cam(0, 0, -350.0f); // TODO: movable camera
    //    const float focalDistance = 300.0f;
    static constexpr float xOffset{ Camera::WINDOW_WIDTH / 2.0f };
    static constexpr float yOffset{ Camera::WINDOW_HEIGHT / 2.0f };
    
    float x = point.x - position.x; // display x
    float y = point.y - position.y; // display y
    float z = 0.0f;
    float deltaZ = point.z - position.z; // cam transform zs
    
    if (inView(point)) {
        // check that point is in front of the camera
        // FUTURE: add more points so cube can be zoomed into
        x = (Camera::FOCAL_DISTANCE / deltaZ) * x + position.x + xOffset;
        y = (Camera::FOCAL_DISTANCE / deltaZ) * y + position.y + yOffset;
        z = 1.0f;
    }
    
    return {x, y, z};
}
