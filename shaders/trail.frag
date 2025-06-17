#version 460

layout(location = 0) in vec4 color;
layout(location = 0) out vec4 fragcolor;

void main()
{
    vec4 n_color = vec4(1, 1, 1, 1);
    n_color.g = 0;
    fragcolor = n_color;
}
