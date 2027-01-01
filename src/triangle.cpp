#include "triangle.hpp"

#include <glm/ext/vector_float2.hpp>
#include <glm/ext/vector_float3.hpp>
namespace {
 
// Counter-clockwise, with UVs matching each corner of the texture.
const std::vector<Vertex> kVertices = {
    //  position              color              uv
    {{-0.5f, -0.5f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},  // bottom left
    {{ 0.5f, -0.5f, 0.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},  // bottom right
    {{ 0.0f,  0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.5f, 1.0f}},  // top
};
 
constexpr float kSpeed = 1.0f;  // NDC units per second
 
}  

Triangle::Triangle(std::shared_ptr<Shader> shader, std::shared_ptr<Texture> texture, float x,
                   float y)
    : _mesh(kVertices), _shader(std::move(shader)), _texture(std::move(texture)), _x(x), _y(y) {}

void Triangle::draw() const {
    _shader->useShader();
    _shader->setVec2("uOffset", glm::vec2(_x, _y));  // see note: add this to Shader
    _shader->setInt("uTexture", 0);  // see note: add this to Shader
    _texture->bind(0);
    _mesh.draw();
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
