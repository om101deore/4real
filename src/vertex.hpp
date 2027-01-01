#pragma once
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

// Single source of truth for the vertex layout.
// Shader locations: 0 = position, 1 = color, 2 = uv.
struct Vertex {
    glm::vec3 position;  // location 0
    glm::vec3 color;     // location 1
    glm::vec2 uv;        // location 2
};

// Guards against padding or SIMD alignment sneaking into glm types.
static_assert(sizeof(Vertex) == 8 * sizeof(float), "Vertex must be tightly packed");
