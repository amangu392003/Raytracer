#include "renderer/Renderer.hpp"
#include <fstream>
#include <limits>
#include <cmath>

Renderer::Renderer(const Scene& scene) : scene(scene) {}

void Renderer::render(const std::string& filename) {
    int width = scene.camera.width;
    int height = scene.camera.height;
    std::vector<Color> framebuffer(width * height);

    Color backgroundColor(0, 0, 0);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Ray ray = scene.camera.getRay(x, y);
            Color pixelColor = backgroundColor;
            float closest = std::numeric_limits<float>::max();

            for (const auto& prim : scene.primitives) {
                float t;
                Vector3D normal;

                if (prim->intersect(ray, t, normal) && t < closest) {
                    closest = t;
                    Color baseColor = prim->getColor();
                    Vector3D intersectionPoint = ray.at(t);

                    float ambient = 0.0f;
                    Color ambientColor(0, 0, 0);
                    Color diffuseColor(0, 0, 0);
                    Color specularColor(0, 0, 0);

                    for (const auto& light : scene.lights) {
                        auto ambientLight = std::dynamic_pointer_cast<AmbientLight>(light);
                        if (ambientLight) {
                            ambient += ambientLight->getIntensity(intersectionPoint);
                            continue;
                        }

                        Vector3D lightDir = light->getDirection(intersectionPoint).normalize();

                        // SHADOW RAY TEST
                        Ray shadowRay(intersectionPoint + normal * 0.001f, lightDir);
                        bool inShadow = false;
                        for (const auto& obj : scene.primitives) {
                            float t_shadow;
                            Vector3D tmpNormal;
                            if (obj->intersect(shadowRay, t_shadow, tmpNormal)) {
                                inShadow = true;
                                break;
                            }
                        }

                        if (!inShadow) {
                            float diff = std::max(0.0f, normal.dot(lightDir));
                            diffuseColor = diffuseColor + (baseColor * diff * light->getIntensity(intersectionPoint));

                            Vector3D viewDir = (scene.camera.position - intersectionPoint).normalize();
                            Vector3D reflectDir = lightDir - normal * 2.0f * lightDir.dot(normal);
                            float spec = std::pow(std::max(viewDir.dot(reflectDir), 0.0f), 32); // Shininess factor
                            specularColor = specularColor + (light->getColor() * spec * light->getIntensity(intersectionPoint));
                        }
                    }

                    ambient = std::min(ambient, 1.0f);
                    ambientColor = baseColor * ambient;

                    pixelColor = ambientColor + diffuseColor + specularColor;
                    pixelColor.clamp();
                }
            }
            framebuffer[y * width + x] = pixelColor;
        }
    }

    std::ofstream ofs(filename);
    ofs << "P3\n" << width << " " << height << "\n255\n";
    for (const auto& color : framebuffer) {
        ofs << (int)color.getR() << " " << (int)color.getG() << " " << (int)color.getB() << "\n";
    }
    ofs.close();
}

Color Renderer::trace(const Ray& ray) {
    float closest = std::numeric_limits<float>::max();
    Color hitColor(0, 0, 0);

    const auto& primitives = scene.primitives;

    for (const auto& prim : primitives) {
        float t;
        Vector3D normal;
        if (prim->intersect(ray, t, normal) && t < closest) {
            closest = t;
            hitColor = prim->getColor();
        }
    }
    return hitColor;
}
