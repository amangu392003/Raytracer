#pragma once

#include "interface/IPrimitive.hpp"
#include "maths/Vector3D.hpp"
#include "maths/Color.hpp"

class Sphere : public IPrimitive {
private:
    Vector3D center;
    float radius;
    Color color;

public:
    Sphere(const Vector3D& center, float radius, const Color& color);
    ~Sphere() override = default;

    bool intersect(const Ray& ray, float& t, Vector3D& normal) const override;
    Color getColor() const override;
    void translate(const Vector3D& translation) override;
};
