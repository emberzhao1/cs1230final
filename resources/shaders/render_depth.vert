#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec2 uv_pos;

out vec2 shadow_uv;

void main() {

    shadow_uv = uv_pos;

    gl_Position = vec4(position, 1.0);
}



// RENDER SINGLE DEPTH MAP (for debug purposes)