#include "lights/PointLight.hpp"

PointLight::PointLight(const Vector3D& position, float intensity, const Color& color)
    : position_(position), intensity_(intensity), color_(color) {}

Vector3D PointLight::getDirection(const Vector3D& point) const {
    return (position_ - point).normalize();
}

float PointLight::getIntensity(const Vector3D&) const {
    return intensity_;
}

Color PointLight::getColor() const {
    return color_;
}
