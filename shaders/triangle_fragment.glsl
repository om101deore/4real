#version 330 core
out vec4 FragColor;
in vec3 outVec;

void main()
{
    FragColor = abs(vec4(outVec, 1.0f));
} 
