#version 460

layout(location = 0) in vec2 FragUV;
layout(location = 0) out vec4 FragColor;

void main()
{
    FragColor = vec4(FragUV, 0, 1);
}
