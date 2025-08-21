#pragma once

#include "maths/Vector3D.hpp"
#include "maths/Color.hpp"

class ILight {
public:
    virtual ~ILight() = default;
    virtual Vector3D getDirection(const Vector3D& point) const = 0;
    virtual float getIntensity(const Vector3D& point) const = 0;
    virtual Color getColor() const = 0;
};
