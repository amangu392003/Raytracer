#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "../scenes/Scene.hpp"
#include "../maths/Ray.hpp"
#include "../maths/Color.hpp"
#include <vector>
#include <string>
#include <memory>

class Renderer {
public:
    Renderer(const Scene& scene);

    void render(const std::string& filename);

private:
    const Scene& scene;
    Color trace(const Ray& ray);
};

#endif // RENDERER_HPP
