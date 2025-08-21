#include "lights/DirectionalLight.hpp"

DirectionalLight::DirectionalLight(const Vector3D& dir, float intensity,const Color& color)
    : direction_(dir),
      intensity_(intensity),
      color_(color)
{
    direction_.normalize();
}

Vector3D DirectionalLight::getDirection(const Vector3D&) const {
    return direction_;
}

float    DirectionalLight::getIntensity(const Vector3D&) const {
    return intensity_;
}

Color    DirectionalLight::getColor() const {
    return color_;
}
