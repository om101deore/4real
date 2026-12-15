#pragma once
#include <memory>

 
#include "game_object.hpp"
#include "mesh.hpp"
#include "shader.hpp"
 
// Thin game entity: a position + a shared shader + its own mesh.
// No special member functions needed (rule of zero): Mesh handles GL cleanup.
class Triangle : public GameObject {
public:
    Triangle(std::shared_ptr<Shader> shader, float x = 0.0f, float y = 0.0f);
 
    void draw() const override;
    void handle_input(int key) ;
    void update(double dt, const Input& input) override;
    void on_collide(GameObject& other) override;
 
private:
    Mesh _mesh;
    std::shared_ptr<Shader> _shader;
    float _x;
    float _y;
};
 
