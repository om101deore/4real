#pragma once
#include <glad/glad.h>
#include <vector>
#include "vertex.hpp"


class Mesh {
public:
    // Non indexed mesh (glDrawArrays)
    explicit Mesh(const std::vector<Vertex>& vertices);

    // Non indexed mesh (glDrawElements)
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);

    ~Mesh();

    // move
    Mesh(Mesh&&) noexcept;
    Mesh& operator=(Mesh&&) noexcept;

    // copy
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void draw() const;

private:
    void release() noexcept;
    void upload(const std::vector<Vertex>& vertices, const std::vector<unsigned int>* indices);

private:
    GLuint _vao = 0, _vbo = 0, _ebo = 0;
    GLsizei _vertex_count = 0;  // no ebo
    GLsizei _index_count = 0;   // ebo
};
