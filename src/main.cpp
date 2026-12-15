#include <iostream>
#include <memory>

#include "game_engine.hpp"
#include "shader.hpp"
#include "triangle.hpp"

int main() {
    GameEngine ge;

    auto sh = std::make_shared<Shader>("../shaders/triangle_vertex.glsl",
                                       "../shaders/triangle_fragment.glsl");

    ge.objects.push_back(std::make_unique<Triangle>(sh, 0.0f, 0.0f));
    // ge.objects.push_back(std::make_unique<Triangle>(sh, 0.5f, 0.5f));

    ge.game_loop();
    std::cout << "Exit" << std::endl;

    return 0;
}
