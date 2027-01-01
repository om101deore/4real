#include <iostream>
#include <memory>

#include "game_engine.hpp"
#include "rect.hpp"
#include "triangle.hpp"
#include "shader.hpp"

int main() {
    GameEngine ge;

    auto sh = std::make_shared<Shader>("../shaders/triangle_vertex.glsl",
                                       "../shaders/triangle_fragment.glsl");
    auto tex = std::make_shared<Texture>("../assets/container.jpg");

    ge.objects.push_back(std::make_unique<Rectangle>(sh, tex, 0.0f, 0.0f));

    ge.objects.push_back(std::make_unique<Triangle>(sh, tex,0.5f, 0.5f));

    ge.game_loop();
    std::cout << "Exit" << std::endl;

    return 0;
}
