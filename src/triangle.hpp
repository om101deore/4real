#pragma once
#include <memory>

 
#include "game_object.hpp"
#include "mesh.hpp"
#include "shader.hpp"
#include "texture.hpp"
 
// Thin game entity: a position + a shared shader + its own mesh.
// No special member functions needed (rule of zero): Mesh handles GL cleanup.
class Triangle : public GameObject {
public:
    Triangle(std::shared_ptr<Shader> shader, std::shared_ptr<Texture> texture,float x = 0.0f, float y = 0.0f);
 
    void draw() const override;
    void update(double dt, const Input& input) override;
    void on_collide(GameObject& other) override;
 
private:
    Mesh _mesh;
    std::shared_ptr<Shader> _shader;
    std::shared_ptr<Texture> _texture;

    float _x;
    float _y;
};
 
