//
//  Camera.hpp
//  quat-cube
//
//  Created by Nathan on 5/28/23.
//

#ifndef Camera_hpp
#define Camera_hpp

#include "Vector3D.hpp"

class Camera {
public:
    
    static inline constexpr int WINDOW_WIDTH{ 500 };
    static inline constexpr int WINDOW_HEIGHT{ 500 };
    static inline constexpr float FOCAL_DISTANCE{ 300.0f };
    static inline constexpr float ZOOM_SPEED{ 3.0f };
    
    Vector3D position;
    Vector3D normal; // facing direction
    
    Camera();
    
    bool inView(const Vector3D& point) const;
    Vector3D get_screen_location(const Vector3D& point) const;
    
};

#endif /* Camera_hpp */
