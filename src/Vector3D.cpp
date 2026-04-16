//
//  Vector3D.cpp
//  quat-cube
//
//  Created by Nathan on 5/24/23.
//

#include "Vector3D.hpp"
#include <cmath> // sqrt

using namespace quat_cube;

Vector3D Vector3D::add(const Vector3D& vec) const {
    return Vector3D{ this->x + vec.x, this->y + vec.y, this->z + vec.z };
}

Vector3D Vector3D::subtract(const Vector3D& vec) const {
    return Vector3D{ this->x - vec.x, this->y - vec.y, this->z - vec.z };
}

Vector3D Vector3D::multiply(const Vector3D& vec) const {
    return Vector3D{ this->x * vec.x, this->y * vec.y, this->z * vec.z };
}

Vector3D Vector3D::divide(const Vector3D& vec) const {
    return Vector3D{ this->x / vec.x, this->y / vec.y, this->z / vec.z };
}

float Vector3D::dot(const Vector3D& vec) const {
    return this->x * vec.x + this->y * vec.y + this->z * vec.z;
}

Vector3D Vector3D::cross(const Vector3D& vec) const {
    Vector3D result = Vector3D();
    
    result.x = this->y * vec.z - this->z * vec.y;
    result.y = this->z * vec.x - this->x * vec.z;
    result.z = this->x * vec.y - this->y * vec.x;
    
    return result;
}

Vector3D Vector3D::normalize() const {
    float length = this->length();
    if (length <= 0.0f) { return c_vecZero; }
    return this->scale(1.0f / length);
}

void Vector3D::set(float x, float y, float z) {
    this->x = x;
    this->y = y;
    this->z = z;
}

void Vector3D::set(const Vector3D& vec) {
    set(vec.x, vec.y, vec.z);
}

bool Vector3D::equals(const Vector3D& vec) {
    return (this->x == vec.x) &&
           (this->y == vec.y) &&
           (this->z == vec.z);
}

void Vector3D::add_inplace(const Vector3D& vec) {
    this->x += vec.x;
    this->y += vec.y;
    this->z += vec.z;
}

void Vector3D::subtract_inplace(const Vector3D& vec) {
    this->x -= vec.x;
    this->y -= vec.y;
    this->z -= vec.z;
}

void Vector3D::scale_inplace(float scalar) {
    this->x *= scalar;
    this->y *= scalar;
    this->z *= scalar;
}

float Vector3D::length() const {
    return std::sqrt(
        this->x * this->x +
        this->y * this->y +
        this->z * this->z
    );
}
