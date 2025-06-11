#version 460

layout(location = 0) in vec2 position;
layout(location = 1) in vec2 viewport;
layout(location = 0) out vec2 FragUV;

void main() {
    vec2 n_position = ((position / viewport) * 2.);

    gl_Position = vec4(n_position * vec2(1, -1), 0.0f, 1.0f);
    FragUV = (position / 2) + .5;
}
