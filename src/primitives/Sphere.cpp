#include "primitives/Sphere.hpp"
#include <cmath>
#include <iostream>

Sphere::Sphere(const Vector3D& center, float radius, const Color& color)
    : center(center), radius(radius), color(color) {}

bool Sphere::intersect(const Ray& ray, float& t, Vector3D& normal) const {
    Vector3D oc = ray.origin - center;
    
    float a = 1.0f;
    float b = 2.0f * oc.dot(ray.direction);
    float c = oc.dot(oc) - radius * radius;
    float discriminant = b * b - 4 * a * c;
    
    if (discriminant < 0) {
        return false;
    }

    float sqrtDiscriminant = std::sqrt(discriminant);
    float t1 = (-b - sqrtDiscriminant) / (2.0f * a);
    float t2 = (-b + sqrtDiscriminant) / (2.0f * a);

    if (t1 > 0.001f) {
        t = t1;
    } else if (t2 > 0.001f) {
        t = t2;
    } else {
        return false;
    }
    Vector3D intersectionPoint = ray.at(t);
    normal = (intersectionPoint - center).normalize();
    
    return true;
}

Color Sphere::getColor() const {
    return color;
}

void Sphere::translate(const Vector3D& translation) {
    center = center + translation;
}
