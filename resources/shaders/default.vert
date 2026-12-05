#version 330 core

layout(location = 0) in vec3 obj_spa_pos;
layout(location = 1) in vec3 normal;

out vec4 world_spa_pos;
out vec4 world_spa_norm;

uniform mat4 m_model;
uniform mat4 MVP;


void main() {

    world_spa_pos = m_model * vec4(obj_spa_pos, 1);
    world_spa_norm = vec4(normalize(transpose(inverse(mat3(m_model))) * normal), 0);

    // vec4 light_spa = lightSpaceMatrix * world_spa_pos;
    // light_spa = light_spa.xyz / light_spa.w; // perspective divide
    // shadow_uv = (light_spa.xy * 0.5) + 0.5;
    // curDepth = light_spa.z;

    gl_Position = MVP * vec4(obj_spa_pos, 1);
}


// RENDER SCENE NORMALLY