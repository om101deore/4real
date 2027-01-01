#include "rect.hpp"

#include <glm/ext/vector_float2.hpp>

namespace {

// Quad: 4 unique vertices, counter-clockwise starting at bottom left.
const std::vector<Vertex> kVertices = {
    //  position               color                uv
    {{-0.5f, -0.5f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},  // 0 bottom left
    {{ 0.5f, -0.5f, 0.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},  // 1 bottom right
    {{ 0.5f,  0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},  // 2 top right
    {{-0.5f,  0.5f, 0.0f}, {1.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},  // 3 top left
};

// Two triangles sharing the diagonal 0-2, both counter-clockwise.
const std::vector<unsigned int> kIndices = {
    0, 1, 2,  // bottom-right triangle
    2, 3, 0,  // top-left triangle
};

}  // namespace



Rectangle::Rectangle(std::shared_ptr<Shader> shader, std::shared_ptr<Texture> texture, float x,
                     float y)
    : _mesh(kVertices, kIndices), _tex(texture), _shader(shader), _position(glm::vec2(x, y)) {}

void Rectangle::draw() const {
    _shader->useShader();
    _shader->setVec2("uOffset", _position);  // see note: add this to Shader
    _shader->setInt("uTexture", 0);                   // see note: add this to Shader
    _tex->bind(0);
    _mesh.draw();
}
Rectangle::~Rectangle() {}
