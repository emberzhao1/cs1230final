#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;

out vec3 fragWorldPos;
out vec3 fragWorldNormal;

void main(){
    // transform vertex postion to world space
    vec4 worldPos = model * vec4(position, 1.0);
    fragWorldPos = vec3(worldPos);

    // transform normal to world space using inverse-transpost of the model matrix
    fragWorldNormal = normalize(mat3(transpose(inverse(model))) * normal);

    // compute clip space position required by openGL
    gl_Position = proj * view * worldPos;

}