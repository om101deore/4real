#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>


/* GameEngine
 *
 * Handle Input
 * Init and Destroy window and opengl objects in ctor and dtor
 *
 */

class GameEngine {
public:
    GameEngine();
    GameEngine(GameEngine&&) = delete;
    GameEngine(const GameEngine&) = delete;
    GameEngine& operator=(GameEngine&&) = delete;
    GameEngine& operator=(const GameEngine&) = delete;
    ~GameEngine();
    void game_loop();

private:
    GLFWwindow* _game_window;
    const unsigned int _width = 800;
    const unsigned int _height = 600;

    static void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
        glViewport(0, 0, width, height);
    }

    void processInput(GLFWwindow* window);

};


