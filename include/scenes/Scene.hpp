#ifndef SCENE_HPP
#define SCENE_HPP

#include "Camera.hpp"
#include "../interface/IPrimitive.hpp"
#include "../interface/ILight.hpp"
#include "../primitives/Sphere.hpp"
#include "../primitives/Plane.hpp"
#include "../lights/DirectionalLight.hpp"
#include "../lights/AmbientLight.hpp"

#include <vector>
#include <string>
#include <memory>
#include <libconfig.h++>

class Scene {
public:
    Camera camera;
    std::vector<std::shared_ptr<IPrimitive>> primitives;
    std::vector<std::shared_ptr<ILight>> lights;

    Scene(int width, int height, const Vector3D& position, const Vector3D& rotation, float fieldOfView);
    Scene();

    void loadScene(const std::string& filename);

private:
    void loadCamera(const libconfig::Config& cfg);
    void loadPrimitives(const libconfig::Config& cfg);
    void loadLights(const libconfig::Config& cfg);
};

#endif // SCENE_HPP
