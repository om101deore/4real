#include "mesh.hpp"

#include <cstddef>
#include <stdexcept>
#include <utility>

Mesh::Mesh(const std::vector<Vertex>& vertices) {
    upload(vertices, nullptr);
}

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices) {
    upload(vertices, &indices);
}

void Mesh::upload(const std::vector<Vertex>& vertices, const std::vector<unsigned int>* indices) {
    if (vertices.empty()) throw std::invalid_argument("Mesh: vertex data empty.");

    _vertex_count = static_cast<GLsizei>(vertices.size());
    
    glGenVertexArrays(1, &_vao);
    glGenBuffers(1, &_vbo);

    glBindVertexArray(_vao);

    glBindBuffer(GL_ARRAY_BUFFER, _vbo);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
                 vertices.data(), GL_STATIC_DRAW);

    if (indices) {
        glGenBuffers(1, &_ebo);
        // EBO binding is stored in the VAO, so do NOT unbind it before the VAO.
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                     static_cast<GLsizeiptr>(indices->size() * sizeof(unsigned int)),
                     indices->data(), GL_STATIC_DRAW);
        _index_count = static_cast<GLsizei>(indices->size());
    }

    constexpr GLsizei stride = sizeof(Vertex);

    // Layout
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Vertex, position))); 
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Vertex, color)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(offsetof(Vertex, uv)));
    glEnableVertexAttribArray(2);


    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);  // safe: not part of VAO state
}

Mesh::~Mesh() {
    release();
}

Mesh::Mesh(Mesh&& other) noexcept
    : _vao(std::exchange(other._vao, 0)),
      _vbo(std::exchange(other._vbo, 0)),
      _ebo(std::exchange(other._ebo, 0)),
      _vertex_count(std::exchange(other._vertex_count, 0)),
      _index_count(std::exchange(other._index_count, 0)) {}

Mesh& Mesh::operator=(Mesh&& other) noexcept {
    if (this != &other) {
        release();
        _vao = std::exchange(other._vao, 0);
        _vbo = std::exchange(other._vbo, 0);
        _ebo = std::exchange(other._ebo, 0);
        _vertex_count = std::exchange(other._vertex_count, 0);
        _index_count = std::exchange(other._index_count, 0);
    }
    return *this;
}

void Mesh::release() noexcept {
    if (_ebo) glDeleteBuffers(1, &_ebo);
    if (_vbo) glDeleteBuffers(1, &_vbo);
    if (_vao) glDeleteVertexArrays(1, &_vao);
    _ebo = _vbo = _vao = 0;
}

void Mesh::draw() const {
    glBindVertexArray(_vao);
    if (_ebo) {
        glDrawElements(GL_TRIANGLES, _index_count, GL_UNSIGNED_INT, nullptr);
    } else {
        glDrawArrays(GL_TRIANGLES, 0, _vertex_count);
    }
    glBindVertexArray(0);
}
