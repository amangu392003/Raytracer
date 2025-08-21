#pragma once
#include "interface/ILight.hpp"
#include "maths/Vector3D.hpp"
#include "maths/Color.hpp"

class DirectionalLight : public ILight
{
public:
    DirectionalLight(const Vector3D& direction,
                     float intensity = 1.f,
                     const Color& color = Color(255, 255, 255));
    ~DirectionalLight() override = default;

    Vector3D getDirection(const Vector3D& /*pt*/) const override;
    float    getIntensity(const Vector3D& /*pt*/) const override;
    Color    getColor() const override;

private:
    Vector3D direction_;
    float intensity_;
    Color color_;
};
