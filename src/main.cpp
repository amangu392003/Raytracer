#include "scenes/Scene.hpp"
#include "renderer/Renderer.hpp"
#include <iostream>

int main(void)
{

    Scene scene;
    scene.loadScene("include/scenes/basic.cfg");
    Renderer renderer(scene);
    renderer.render("output.ppm");

    return 0;
}
