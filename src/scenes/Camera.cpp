#include "../include/scenes/Camera.hpp"
#include "../include/maths/Vector3D.hpp"
#include <libconfig.h++>
#include <iostream>

Camera::Camera(int width, int height, const Vector3D& position, const Vector3D& rotation, float fieldOfView)
    : width(width), height(height), position(position), rotation(rotation), fieldOfView(fieldOfView) {}

void Camera::loadFromConfig(const libconfig::Setting& cameraSetting) {
    width = static_cast<int>(cameraSetting["resolution"]["width"]);
    height = static_cast<int>(cameraSetting["resolution"]["height"]);

    position = Vector3D(
        static_cast<float>(cameraSetting["position"]["x"]),
        static_cast<float>(cameraSetting["position"]["y"]),
        static_cast<float>(cameraSetting["position"]["z"])
    );
    
    rotation = Vector3D(
        static_cast<float>(cameraSetting["rotation"]["x"]),
        static_cast<float>(cameraSetting["rotation"]["y"]),
        static_cast<float>(cameraSetting["rotation"]["z"])
    );

    fieldOfView = static_cast<float>(cameraSetting["fieldOfView"]);
}

Vector3D applyRotation(const Vector3D& dir, const Vector3D& rot) {
    float rx = rot.getX() * M_PI / 180.0f;
    float ry = rot.getY() * M_PI / 180.0f;
    float rz = rot.getZ() * M_PI / 180.0f;

    Vector3D rotated = dir;

    rotated = Vector3D(
        rotated.getX() * cos(rz) - rotated.getY() * sin(rz),
        rotated.getX() * sin(rz) + rotated.getY() * cos(rz),
        rotated.getZ()
    );

    rotated = Vector3D(
        rotated.getX() * cos(ry) + rotated.getZ() * sin(ry),
        rotated.getY(),
        -rotated.getX() * sin(ry) + rotated.getZ() * cos(ry)
    );

    rotated = Vector3D(
        rotated.getX(),
        rotated.getY() * cos(rx) - rotated.getZ() * sin(rx),
        rotated.getY() * sin(rx) + rotated.getZ() * cos(rx)
    );

    return rotated;
}

Ray Camera::getRay(int x, int y) const {
    float aspectRatio = float(width) / float(height);
    float nx = (2 * (x + 0.5f) / width - 1) * aspectRatio * tan(fieldOfView / 2.0f);
    float ny = (1 - 2 * (y + 0.5f) / height) * tan(fieldOfView / 2.0f);

    Vector3D direction = Vector3D(nx, ny, -1).normalize();

    direction = applyRotation(direction, rotation);    

    return Ray(position, direction);
}
