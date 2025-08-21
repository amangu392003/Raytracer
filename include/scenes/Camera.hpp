#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "../maths/Vector3D.hpp"
#include "../maths/Ray.hpp"
#include <cmath>
#include <libconfig.h++>

class Camera {
public:
    int width, height;
    Vector3D position;
    Vector3D rotation;
    float fieldOfView;

    Camera(int width, int height, const Vector3D& position, const Vector3D& rotation, float fieldOfView);
    
    void loadFromConfig(const libconfig::Setting& cameraSetting);

    Ray getRay(int x, int y) const;

private:
    void setPosition(const Vector3D& position);
    void setRotation(const Vector3D& rotation);
    void setFOV(float fov);
    void setResolution(int width, int height);
};

#endif // CAMERA_HPP
