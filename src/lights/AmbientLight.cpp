#include "lights/AmbientLight.hpp"

AmbientLight::AmbientLight(float intensity, const Color& color)
    : intensity_(intensity), color_(color) {}

Vector3D AmbientLight::getDirection(const Vector3D&) const {
    return {};
}

float    AmbientLight::getIntensity(const Vector3D&) const {
    return intensity_;
}

Color    AmbientLight::getColor() const {
    return color_;
}
