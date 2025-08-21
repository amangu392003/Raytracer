#include "primitives/Plane.hpp"

Plane::Plane(const std::string& axis, float position, const Color& color) : distance(position), color(color) {
    if (axis == "X") {
        normal = Vector3D(1.0f, 0.0f, 0.0f);
    } else if (axis == "Y") {
        normal = Vector3D(0.0f, 1.0f, 0.0f);
    } else if (axis == "Z") {
        normal = Vector3D(0.0f, 0.0f, 1.0f);
    } else {
        normal = Vector3D(0.0f, 0.0f, 1.0f);
    }
}

Plane::Plane(const Vector3D& normal, float distance, const Color& color)
    : normal(normal.normalize()), distance(distance), color(color) {}

bool Plane::intersect(const Ray& ray, float& t, Vector3D& normal) const {
    float denom = this->normal.dot(ray.direction);
    
    if (std::abs(denom) < 0.001f) {
        return false;
    }
    Vector3D planePoint = this->normal * distance;
    Vector3D rayToPlane = planePoint - ray.origin;
    t = rayToPlane.dot(this->normal) / denom;
    if (t < 0.001f) {
        return false;
    }
    normal = (denom < 0) ? this->normal : this->normal * -1.0f;
    
    return true;
}

Color Plane::getColor() const {
    return color;
}

void Plane::translate(const Vector3D& translation) {
    float newDistance = distance + translation.dot(normal);
    distance = newDistance;
}
