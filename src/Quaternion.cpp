//
//  Quaternion.cpp
//  quat-cube
//
//  Created by Nathan on 5/26/23.
//

#include "Quaternion.hpp"
#include <cmath> // sqrt, sin, cos

Quaternion::Quaternion(float x, float y, float z, float w) :
    vec(Vector3D{x, y, z}),
    scalar(w)
{
}

Quaternion::Quaternion(const Vector3D& vec, float w) :
    vec(vec),
    scalar(w)
{
}

Quaternion Quaternion::multiply(const Quaternion& quat) const {
    // result vector
    Vector3D cross = this->vec.cross(quat.vec);
    Vector3D q2Scaled = quat.vec.scale(this->scalar);
    Vector3D q1Scaled = this->vec.scale(quat.scalar);
    Vector3D resultVec = cross.add(q2Scaled).add(q1Scaled);
    
    // result scalar
    float resultScalar = (this->scalar * quat.scalar) - (this->vec.dot(quat.vec));
    
    return Quaternion{ resultVec, resultScalar };
}

Quaternion Quaternion::invert() const {
    float length = this->length();
    if (length == 0.0f) { return *this; }
    float lengthSquared = length * length;
    
    Vector3D inverseVec = this->vec.scale(-1.0f / lengthSquared);
    float inverseScalar = this->scalar / lengthSquared;
    
    return Quaternion{ inverseVec, inverseScalar };
}

Quaternion Quaternion::conjugate() const {
    // normalized quat inverse == conjugate
    Vector3D inverseVec = this->vec.scale(-1.0f);
    return Quaternion{ inverseVec, this->scalar };
}

float Quaternion::length() const {
    return std::sqrt(
        this->vec.x * this->vec.x +
        this->vec.y * this->vec.y +
        this->vec.z * this->vec.z +
        this->scalar * this->scalar
    );
}

void Quaternion::normalize() {
    float length = this->length();
    if (length > 0.0f) {
        this->vec.scale_inplace(1.0f / length);
        this->scalar = this->scalar / length;
    }
}

Quaternion Quaternion::angleAxisToQuat(float radians, const Vector3D& axis) {
    Vector3D vec = axis.scale(std::sin(radians * 0.5f));
    float scalar = std::cos(radians * 0.5f);
    return Quaternion{ vec, scalar };
}
