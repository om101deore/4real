#version 330 core

layout(location = 0) in vec3 aPos;
uniform vec2 uOffset;
out vec4 oPos;
void main()
{
    oPos = vec4(aPos, 1.0f);
    gl_Position = vec4(aPos.xy + uOffset, aPos.z, 1.0);
}
