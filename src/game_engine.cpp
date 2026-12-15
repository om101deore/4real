#include "game_engine.hpp"

#include <GLFW/glfw3.h>

#include <stdexcept>

GameEngine::GameEngine() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    _game_window = glfwCreateWindow(_width, _height, "opengl_window", NULL, NULL);
    if (_game_window == NULL) {
        glfwDestroyWindow(_game_window);
        glfwTerminate();
        throw std::runtime_error("Failed to create window");
    }

    glfwMakeContextCurrent(_game_window);
    glfwSetFramebufferSizeCallback(_game_window, GameEngine::framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        glfwDestroyWindow(_game_window);
        glfwTerminate();
        throw std::runtime_error("Failed to initialize GLAD");
    }
}

GameEngine::~GameEngine() {
    objects.clear();
    glfwTerminate();
}

void GameEngine::game_loop() {
    while (!glfwWindowShouldClose(_game_window)) {
        processInput(_game_window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

        glClear(GL_COLOR_BUFFER_BIT);

        draw_objects();

        glfwSwapBuffers(_game_window);
        glfwPollEvents();
    }
}

void GameEngine::processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);

    constexpr int keys[] = {GLFW_KEY_LEFT, GLFW_KEY_RIGHT, GLFW_KEY_UP, GLFW_KEY_DOWN};

    for (int key : keys) {
        if (glfwGetKey(window, key) == GLFW_PRESS) {
            for (auto& obj : objects) obj->handle_input(key);
        }
    }
}

void GameEngine::draw_objects() const {
    for (auto& obj : objects) {
        obj->draw();
    }
}
