#pragma once

#include "maths/Ray.hpp"
#include "maths/Vector3D.hpp"
#include "maths/Color.hpp"

class IPrimitive {
public:
    virtual ~IPrimitive() = default;

    virtual bool intersect(const Ray& ray, float& t, Vector3D& normal) const = 0;
    virtual Color getColor() const = 0;
    virtual void translate(const Vector3D& translation) = 0;
};
