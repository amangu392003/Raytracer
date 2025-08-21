#pragma once

#include "maths/Vector3D.hpp"

class ITransformation {
public:
    virtual ~ITransformation() = default;

    virtual Vector3D apply(const Vector3D& point) const = 0;
};
