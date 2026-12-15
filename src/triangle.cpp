#include "triangle.hpp"

#include <glm/ext/vector_float2.hpp>

namespace {
const std::vector<float> kTriangleVertices = {
    -0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f,
};

constexpr float kMoveStep = 0.05f;
}  // namespace

Triangle::Triangle(std::shared_ptr<Shader> shader, float x, float y)
    : _mesh(kTriangleVertices), _shader(std::move(shader)), _x(x), _y(y) {}

void Triangle::draw() const {
    _shader->useShader();
    _shader->setVec2("uOffset", glm::vec2(_x, _y));  // see note: add this to Shader
    _mesh.draw();
}

void Triangle::handle_input(int key) {
    switch (key) {
        case GLFW_KEY_LEFT:
            _x -= kMoveStep;
            break;
        case GLFW_KEY_RIGHT:
            _x += kMoveStep;
            break;
        case GLFW_KEY_UP:
            _y += kMoveStep;
            break;
        case GLFW_KEY_DOWN:
            _y -= kMoveStep;
            break;
        default:
            break;
    }
}
void Triangle::update(const double dt, const Input& in) {
    float speed = 1.0f;
    if (in.is_down(GLFW_KEY_LEFT)) {
        _x -= speed * dt;
    }
    if (in.is_down(GLFW_KEY_RIGHT)) {
        _x += speed * dt;
    }
    if (in.is_down(GLFW_KEY_UP)) {
        _y += speed * dt;
    }
    if (in.is_down(GLFW_KEY_DOWN)) {
        _y -= speed * dt;
    }
}
void Triangle::on_collide(GameObject& /*other*/) {}
