#version 330 core

// vertex attributes receiver from the vertex buffer
layout (location = 0) in vec3 objPosition; // vertex pos in object space
layout (location = 1) in vec3 normal; // vertex normal in object space

// outputs passed to the fragment shader
out vec3 worldPosition; // vertex pos in world space
out vec3 worldNormal; // vertex normal in world space

uniform mat4 modelMatrix; // obj --> world
uniform mat4 viewMatrix; // world --> camera
uniform mat4 projMatrix; // camera --> clip

void main() {
   // transform vertex pos from object to world space
   worldPosition = vec3(modelMatrix * vec4(objPosition, 1.0f));

   // transform vertex normal from object to world space
   mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
   worldNormal = normalize(normalMatrix * normal);

   // obtain final clip-space position
   gl_Position = projMatrix * viewMatrix * vec4(worldPosition, 1.0f);
}