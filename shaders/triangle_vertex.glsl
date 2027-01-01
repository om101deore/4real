#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 2) in vec2 aTexCoord;
uniform vec2 uOffset;
out vec2 TexCoord;

void main()
{
    TexCoord = aTexCoord;

    vec3 Pos = vec3(aPos.xy + uOffset.xy, aPos.z);
    gl_Position = vec4(Pos, 1.0f);
}
