#include "game_engine.hpp"

#include <GLFW/glfw3.h>

#include <stdexcept>

void GameEngine::framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void GameEngine::key_callback(GLFWwindow* window, int key, int /*scancode*/, int action,
                              int /*mods*/) {

    auto* engine = static_cast<GameEngine*>(glfwGetWindowUserPointer(window));
    if (engine) engine->_input.on_key(key, action);
}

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



    // resize window
    glfwSetFramebufferSizeCallback(_game_window, framebuffer_size_callback);

    // 
    glfwSetWindowUserPointer(_game_window, this);
    glfwSetKeyCallback(_game_window, key_callback);


    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        glfwDestroyWindow(_game_window);
        glfwTerminate();
        throw std::runtime_error("Failed to initialize GLAD");
    }
}

GameEngine::~GameEngine() {
    objects.clear();
    glfwDestroyWindow(_game_window);
    glfwTerminate();
}

void GameEngine::game_loop() {
    double last_time = glfwGetTime();

    while (!glfwWindowShouldClose(_game_window)) {
        const double now = glfwGetTime();
        const double dt = now - last_time;
        last_time = now;

        _input.begin_frame();
        glfwPollEvents();

        update_objects(dt);
        processInput(_game_window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

        glClear(GL_COLOR_BUFFER_BIT);

        draw_objects();

        glfwSwapBuffers(_game_window);
    }
}

void GameEngine::processInput(GLFWwindow * window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);
}



void GameEngine::draw_objects() const {
    for (auto& obj : objects) {
        obj->draw();
    }
}

void GameEngine::update_objects(const double dt) {
    for (auto& obj : objects) obj->update(dt, _input);
};
