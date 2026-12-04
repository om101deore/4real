#pragma once
#include "game_object.hpp"
#include "shader.hpp"

class Triangle : public GameObject {
public:
    Triangle();
    Triangle(Triangle&&) = default;
    Triangle(const Triangle&) = delete;
    Triangle& operator=(Triangle&&) = default;
    Triangle& operator=(const Triangle&) = delete;
    ~Triangle();

public:
    void draw() const override;

    void handle_input(int key) override;
    void update(double dt) override;
    void on_collide() override;

private:
    // clang-format off
    float _vertices[9] = {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f
    };

    // clang-format on

    unsigned int _vbo;
    unsigned int _vao;
    Shader _shader_program = Shader("../shaders/triangle_vertex.glsl", "../shaders/triangle_fragment.glsl");
};

