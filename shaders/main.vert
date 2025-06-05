#version 460

layout(location = 0) in vec2 position;
layout(location = 1) in vec4 color;
layout(location = 2) in vec2 offset;
layout(location = 3) in vec4 tint;

layout(location = 0) out vec4 v_color;

layout(set = 1, binding = 0, std140) uniform Camera {
    vec4 viewport;
};

void main() {
    vec4 t_viewport = viewport;
    vec2 n_position = ((position / t_viewport.zw) * 2.);
    vec2 n_viewport = ((t_viewport.xy / t_viewport.zw) * 2.) - 1.;
    vec2 n_offset = ((offset / t_viewport.zw) * 2.);

    // vec2 n_position = ((position / viewport.zw) * 2.);
    // vec2 n_viewport = ((viewport.xy / viewport.zw) * 2.) - 1.;
    // vec2 n_offset = ((offset / viewport.zw) * 2.);
    gl_Position = vec4((n_position + n_offset + n_viewport) * vec2(1, -1), 0.0f, 1.0f);
    v_color = color * tint;
}
