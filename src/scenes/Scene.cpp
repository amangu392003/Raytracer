#include "scenes/Scene.hpp"
#include "../../include/scenes/Camera.hpp"
#include "../../include/lights/PointLight.hpp"
#include <iostream>
#include <string>

Color parseColor(const libconfig::Setting& colorSetting) {
    return Color(
        static_cast<uint8_t>(static_cast<int>(colorSetting["r"])),
        static_cast<uint8_t>(static_cast<int>(colorSetting["g"])),
        static_cast<uint8_t>(static_cast<int>(colorSetting["b"]))
    );
}

Scene::Scene(int width, int height, const Vector3D& position, const Vector3D& rotation, float fieldOfView)
    : camera(width, height, position, rotation, fieldOfView) {
}

Scene::Scene() : camera(800, 600, Vector3D(0, 0, 0), Vector3D(0, 0, 0), 60.0f) {
}

void Scene::loadScene(const std::string& filename) {
    try {
        libconfig::Config cfg;
        cfg.readFile(filename.c_str());

        loadCamera(cfg);
        loadPrimitives(cfg);
        loadLights(cfg);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        exit(1);
    }
}

void Scene::loadCamera(const libconfig::Config& cfg) {
    const libconfig::Setting& cameraSetting = cfg.lookup("camera");

    int width = static_cast<int>(cameraSetting["resolution"]["width"]);
    int height = static_cast<int>(cameraSetting["resolution"]["height"]);
    Vector3D position(
        static_cast<float>(cameraSetting["position"]["x"]),
        static_cast<float>(cameraSetting["position"]["y"]),
        static_cast<float>(cameraSetting["position"]["z"])
    );
    Vector3D rotation(
        static_cast<float>(cameraSetting["rotation"]["x"]),
        static_cast<float>(cameraSetting["rotation"]["y"]),
        static_cast<float>(cameraSetting["rotation"]["z"])
    );
    float fieldOfView = static_cast<float>(cameraSetting["fieldOfView"]);

    camera = Camera(width, height, position, rotation, fieldOfView);
}

void Scene::loadPrimitives(const libconfig::Config& cfg) {
    try {
        const libconfig::Setting& spheresSetting = cfg.lookup("primitives.spheres");
        for (int i = 0; i < spheresSetting.getLength(); ++i) {
            const libconfig::Setting& sphere = spheresSetting[i];
            Vector3D center(
                static_cast<float>(sphere["x"]),
                static_cast<float>(sphere["y"]),
                static_cast<float>(sphere["z"])
            );
            float radius = static_cast<float>(sphere["r"]);
            Color color = parseColor(sphere["color"]);
            primitives.push_back(std::make_shared<Sphere>(center, radius, color));
        }

        const libconfig::Setting& planesSetting = cfg.lookup("primitives.planes");
        for (int i = 0; i < planesSetting.getLength(); ++i) {
            const libconfig::Setting& plane = planesSetting[i];
            std::string axis = plane["axis"];
            float position = static_cast<float>(plane["position"]);
            Color color = parseColor(plane["color"]);
            primitives.push_back(std::make_shared<Plane>(axis, position, color));
        }
    } catch (const libconfig::SettingNotFoundException& e) {
        std::cerr << "Error loading primitives: " << e.what() << std::endl;
    }
}

void Scene::loadLights(const libconfig::Config& cfg) {
    try {
        const libconfig::Setting& lightsSetting = cfg.lookup("lights");

        float ambientIntensity = static_cast<float>(lightsSetting["ambient"]);
        float diffuseIntensity = static_cast<float>(lightsSetting["diffuse"]);

        lights.push_back(std::make_shared<AmbientLight>(ambientIntensity));

        if (lightsSetting.exists("directional") && lightsSetting["directional"].isArray()) {
            const libconfig::Setting& directionalSetting = lightsSetting["directional"];
            for (int i = 0; i < directionalSetting.getLength(); ++i) {
                Vector3D direction(
                    static_cast<float>(directionalSetting[i]["x"]),
                    static_cast<float>(directionalSetting[i]["y"]),
                    static_cast<float>(directionalSetting[i]["z"])
                );
                lights.push_back(std::make_shared<DirectionalLight>(direction, diffuseIntensity));
            }
        }

        if (lightsSetting.exists("point") && lightsSetting["point"].isArray()) {
            const libconfig::Setting& pointSetting = lightsSetting["point"];
            for (int i = 0; i < pointSetting.getLength(); ++i) {
                Vector3D position(
                    static_cast<float>(pointSetting[i]["x"]),
                    static_cast<float>(pointSetting[i]["y"]),
                    static_cast<float>(pointSetting[i]["z"])
                );
                lights.push_back(std::make_shared<PointLight>(position, diffuseIntensity));
            }
        }
    } catch (const libconfig::SettingNotFoundException& e) {
        std::cerr << "Error loading lights: " << e.what() << std::endl;
    }
}

