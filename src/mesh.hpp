#pragma once
#include <glad/glad.h>
#include <cstddef>
#include <vector>

// Vertex layout: location 0 = vec3 position, tightly packed.
class Mesh {                       // RAII for GPU buffers
public:

    // Non indexed mesh (glDrawArrays)
    explicit Mesh(const std::vector<float>& vertices);

    // Non indexed mesh (glDrawElements)
    Mesh(const std::vector<float>& vertices, const std::vector<unsigned int>& indices);


    ~Mesh();

    // move
    Mesh(Mesh&&) noexcept;         
    Mesh& operator=(Mesh&&) noexcept;

    // copy
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    // abstract class methods
    void draw() const;

private:
    void release() noexcept;
    void upload(const std::vector<float>& vertices, const std::vector<unsigned int>* indices);

private:
    unsigned int _vao = 0, _vbo = 0, _ebo=0;
    std::size_t _vertex_count = 0; // no ebo
    std::size_t _index_count = 0;   // ebo
};
