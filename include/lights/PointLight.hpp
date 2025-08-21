#pragma once
#include "interface/ILight.hpp"
#include "maths/Vector3D.hpp"
#include "maths/Color.hpp"

class PointLight : public ILight {
public:
    PointLight(const Vector3D& position, float intensity, const Color& color = Color(255, 255, 255));

    Vector3D getDirection(const Vector3D& point) const override;
    float getIntensity(const Vector3D& point) const override;
    Color getColor() const override;

private:
    Vector3D position_;
    float intensity_;
    Color color_;
};
