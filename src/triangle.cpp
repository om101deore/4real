
#include "triangle.hpp"
#include "shader.hpp"

Triangle::Triangle() {
    glGenBuffers(1, &_vbo);
    glGenVertexArrays(1, &_vao);
    glBindVertexArray(_vao);
    glBindBuffer(GL_ARRAY_BUFFER, _vbo);

    // copies the vertices array data into buffers memory
    glBufferData(GL_ARRAY_BUFFER, sizeof(_vertices), _vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

Triangle::~Triangle() {
    glDeleteBuffers(1, &_vbo);
    glDeleteVertexArrays(1, &_vao);
}

void Triangle::draw() const {
    glBindVertexArray(_vao);
    _shader_program.useShader();

    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void Triangle::handle_input(int key) {}
void Triangle::update(double dt) {}
void Triangle::on_collide() {}
