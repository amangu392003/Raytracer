#pragma once
#include "interface/ILight.hpp"
#include "maths/Vector3D.hpp"
#include "maths/Color.hpp"

class AmbientLight : public ILight
{
public:
    AmbientLight(float intensity = 0.1f,
                 const Color& color = Color(255, 255, 255));
    ~AmbientLight() override = default;

    Vector3D getDirection(const Vector3D&) const override;
    float    getIntensity(const Vector3D&) const override;
    Color    getColor() const override;

private:
    float intensity_;
    Color color_;
};
