#ifndef RAY_HPP
#define RAY_HPP

#include "Vector3D.hpp"

class Ray {
public:
    Vector3D origin;
    Vector3D direction;

    Ray(const Vector3D& origin, const Vector3D& direction) : origin(origin), direction(direction) {}

    Vector3D at(float t) const {
        return origin + direction * t;
    }
};

#endif // RAY_HPP
