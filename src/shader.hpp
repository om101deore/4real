#pragma once

#include <glad/glad.h>

#include <glm/glm.hpp>

class Shader {
public:
    Shader(const char* vertex_path, const char* fragment_path);
    ~Shader();

    Shader(Shader&&) noexcept;
    Shader(const Shader&) = delete;
    Shader& operator=(Shader&&) noexcept;
    Shader& operator=(const Shader&) = delete;

    void useShader() const;
    void setInt(const char* name, int value) const;
    void setFloat(const char* name, float value) const;
    void setMat4(const char* name, const glm::mat4& value) const;
    void setVec3(const char* name, const glm::vec3& value) const;
    void setVec2(const char* name, const glm::vec2& value) const;

private:
    // shader_id is shader program id
    GLuint shader_id = 0;

    // returns compiled shader
    static GLuint compileShader(const char* shader_path, GLenum shader_type);
};
