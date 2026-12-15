#version 330 core

layout(location = 0) in vec3 aPos;
uniform vec2 uOffset;
out vec3 outVec;

void main()
{

    outVec = vec3(aPos.xy + uOffset, aPos.z);
    gl_Position = vec4(outVec, 1.0f);
}
