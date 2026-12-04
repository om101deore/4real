#include "shader.hpp"

#include <fstream>
#include <glm/gtc/type_ptr.hpp>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

Shader::Shader(const char* vertex_path, const char* fragment_path) {
    GLuint v_shader = compileShader(vertex_path, GL_VERTEX_SHADER);
    GLuint f_shader;
    try {
        f_shader = compileShader(fragment_path, GL_FRAGMENT_SHADER);
    } catch (...) {
        glDeleteShader(v_shader);
        throw;
    }

    // make shader program
    shader_id = glCreateProgram();

    glAttachShader(shader_id, v_shader);
    glAttachShader(shader_id, f_shader);

    glLinkProgram(shader_id);

    glDeleteShader(v_shader);
    glDeleteShader(f_shader);

    int success;
    char infoLog[512];
    glGetProgramiv(shader_id, GL_LINK_STATUS, &success);

    if (!success) {
        glGetProgramInfoLog(shader_id, 512, NULL, infoLog);

        std::string logMsg;
        logMsg = "Failed to link program\n" + std::string(infoLog);

        glDeleteProgram(shader_id);

        throw std::runtime_error(logMsg);
    }
}

Shader::~Shader() {
    glDeleteProgram(shader_id);
}

Shader::Shader(Shader&& other) noexcept : shader_id(std::exchange(other.shader_id, 0)) {}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        glDeleteProgram(shader_id);                     // release what we own
        shader_id = std::exchange(other.shader_id, 0);  // take other's, leave it empty
    }
    return *this;
}

GLuint Shader::compileShader(const char* shader_path, GLenum shader_type) {
    std::ifstream shader_file(shader_path);

    if (!shader_file) {
        throw std::runtime_error(std::string("Failed to open shader file: ") + shader_path);
    }

    std::stringstream ss;

    ss << shader_file.rdbuf();
    std::string source = ss.str();
    const char* shader_source = source.c_str();

    unsigned int shader;
    shader = glCreateShader(shader_type);

    glShaderSource(shader, 1, &shader_source, NULL);
    glCompileShader(shader);

    int success;
    char infoLog[512];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);

        std::string logMsg =
            std::string("Couldn't compile shader (") + shader_path + ")\n" + infoLog;

        glDeleteShader(shader);

        throw std::runtime_error(logMsg);
    }
    return shader;
}

void Shader::useShader() const {
    glUseProgram(shader_id);
}

void Shader::setInt(const char* name, int value) const {
    glUniform1i(glGetUniformLocation(shader_id, name), value);
}

void Shader::setFloat(const char* name, float value) const {
    glUniform1f(glGetUniformLocation(shader_id, name), value);
}

void Shader::setMat4(const char* name, const glm::mat4& mat) const {
    glUniformMatrix4fv(glGetUniformLocation(shader_id, name), 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::setVec3(const char* name, const glm::vec3& vec) const {
    glUniform3fv(glGetUniformLocation(shader_id, name), 1, glm::value_ptr(vec));
}

void Shader::setVec2(const char* name, const glm::vec2& vec) const {
    glUniform2fv(glGetUniformLocation(shader_id, name), 1, glm::value_ptr(vec));
}
