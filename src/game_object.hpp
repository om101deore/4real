#pragma once

class GameObject {
public:
    virtual ~GameObject() = default;

    virtual void update(double dt) {}
    virtual void draw() const {}
    virtual void on_collide(GameObject& other) {}
};
