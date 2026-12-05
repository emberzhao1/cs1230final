#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec2 uv_pos;

out vec2 uv_coor;

void main() {

    uv_coor = uv_pos;

    gl_Position = vec4(position, 1.0);
}


// FOR CREP RAYS (BLEND)