#version 460

layout(location = 0) in vec2 position;
layout(location = 1) in vec4 color;
layout(location = 2) in vec2 offset;
layout(location = 0) out vec4 v_color;

void main()
{
    gl_Position = vec4(position + offset, 0.0f, 1.0f);
    v_color = color;
}
