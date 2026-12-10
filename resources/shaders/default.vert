#version 330 core

layout(location = 0) in vec3 obj_spa_pos;
layout(location = 1) in vec3 normal;

//OBJ STUFF
layout(location = 2) in vec2 vert_uv_coor;
layout(location = 3) in vec3 vert_ambient_obj;
layout(location = 4) in vec3 vert_diffuse_obj;
layout(location = 5) in vec3 vert_specular_obj;
layout(location = 6) in float vert_shiny_obj;
layout(location = 7) in float vert_do_texture_obj;

out vec4 world_spa_pos;
out vec4 world_spa_norm;

// OBJ STUFF
out vec2 uv_coor;
out vec3 ambient_obj;
out vec3 diffuse_obj;
out vec3 specular_obj;
out float shiny_obj;
out float yes_texture_obj;


uniform mat4 m_model;
uniform mat4 MVP;


void main() {

    world_spa_pos = m_model * vec4(obj_spa_pos, 1);
    world_spa_norm = vec4(normalize(transpose(inverse(mat3(m_model))) * normal), 0);

    // vec4 light_spa = lightSpaceMatrix * world_spa_pos;
    // light_spa = light_spa.xyz / light_spa.w; // perspective divide
    // shadow_uv = (light_spa.xy * 0.5) + 0.5;
    // curDepth = light_spa.z;

    uv_coor = vert_uv_coor;
    ambient_obj = vert_ambient_obj;
    diffuse_obj = vert_diffuse_obj;
    specular_obj = vert_specular_obj;
    shiny_obj = vert_shiny_obj;
    yes_texture_obj = vert_do_texture_obj;

    gl_Position = MVP * vec4(obj_spa_pos, 1);
}


// RENDER SCENE NORMALLY