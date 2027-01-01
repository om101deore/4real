#pragma once

#include <glm/ext/vector_float2.hpp>
#include <memory>

#include "game_object.hpp"
#include "mesh.hpp"
#include "shader.hpp"
#include "texture.hpp"

class Rectangle :public GameObject{
public:
    Rectangle(std::shared_ptr<Shader> shader, std::shared_ptr<Texture> texture, float x, float y);
    Rectangle(Rectangle&&) = default;
    Rectangle(const Rectangle&) = default;
    Rectangle& operator=(Rectangle&&) = default;
    Rectangle& operator=(const Rectangle&) = default;
    ~Rectangle();


    void draw() const override ;

private:
    Mesh _mesh;
    std::shared_ptr<Texture> _tex;
    std::shared_ptr<Shader> _shader;
    glm::vec2 _position;

};
