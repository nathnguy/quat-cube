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
