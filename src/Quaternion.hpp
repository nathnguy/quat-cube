//
//  Quaternion.hpp
//  quat-cube
//
//  Created by Nathan on 5/26/23.
//

#ifndef Quaternion_hpp
#define Quaternion_hpp

#include "Vector3D.hpp"

class Quaternion {
public:
    Vector3D vec;
    float scalar{ 0.0f };

    Quaternion(float x, float y, float z, float w);
    Quaternion(const Vector3D& vec, float w);
    
    // result is a quaternion that is equivalent to a rotation by
    // quat then a rotation by this
    Quaternion multiply(const Quaternion& quat) const;
    
    Quaternion invert() const;
    Quaternion conjugate() const;
    
    float length() const;
    void normalize();
    
    // axis must be normalized
    static Quaternion angleAxisToQuat(float radians, const Vector3D& axis);
    
};

#endif /* Quaternion_hpp */
