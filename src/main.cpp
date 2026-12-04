#include <iostream>
#include <memory>

#include "game_engine.hpp"
#include "triangle.hpp"

int main() {
    GameEngine ge;

    ge.objects.push_back(std::make_unique<Triangle>());

    ge.game_loop();
    std::cout << "Exit" << std::endl;

    return 0;
}
