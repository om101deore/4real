#pragma once

#include "input.hpp"

class GameObject {
public:
    virtual ~GameObject() = default;

    virtual void update(double dt, const Input& input) {}
    virtual void draw() const = 0;
    virtual void on_collide(GameObject& other) {}
};
