//
//  Vector3D.hpp
//  quat-cube
//
//  Created by Nathan on 5/24/23.
//

#ifndef Vector3D_hpp
#define Vector3D_hpp

class Vector3D {
public:
    
    float x{ 0.0f };
    float y{ 0.0f };
    float z{ 0.0f };
    
    constexpr Vector3D scale(float scalar) const {
        return Vector3D{ this->x * scalar, this->y * scalar, this->z * scalar };
    }

    Vector3D add(const Vector3D& vec) const;
    Vector3D subtract(const Vector3D& vec) const;
    Vector3D multiply(const Vector3D& vec) const;
    Vector3D divide(const Vector3D& vec) const;
    float dot(const Vector3D& vec) const;
    Vector3D cross(const Vector3D& vec) const;
    Vector3D normalize() const;
    
    // in place operations
    void add_inplace(const Vector3D& vec);
    void subtract_inplace(const Vector3D& vec);
    void scale_inplace(float scalar);
    
    void set(float x, float y, float z);
    void set(const Vector3D& vec);
    bool equals(const Vector3D& vec);
    float length() const;
    
};

namespace quat_cube {
inline constexpr Vector3D c_vecZero;
inline constexpr Vector3D c_vecAxisX{ 1.0f, 0.0f, 0.0f };
inline constexpr Vector3D c_vecAxisY{ 0.0f, 1.0f, 0.0f };
}

#endif /* Vector3D_hpp */
