#version 460

layout(location = 0) in vec2 uv;
layout(set = 2, binding = 0) uniform sampler2D atlas;
layout(location = 0) out vec4 color;

void main() {
    // color = texture(atlas, uv);
    color = vec4(1, 0, 1, 1);
}
