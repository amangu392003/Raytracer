#pragma once

#include "interface/IPrimitive.hpp"
#include "maths/Vector3D.hpp"
#include "maths/Color.hpp"
#include <string>

class Plane : public IPrimitive {
private:
    Vector3D normal;
    float distance;
    Color color;

public:
    Plane(const std::string& axis, float position, const Color& color);
    Plane(const Vector3D& normal, float distance, const Color& color);
    ~Plane() override = default;

    bool intersect(const Ray& ray, float& t, Vector3D& normal) const override;
    Color getColor() const override;
    void translate(const Vector3D& translation) override;
};
