#version 330 core

layout (location = 0) in vec3 objPosition;
layout (location = 1) in vec3 color;
out vec3 col;

out vec3 worldPosition;
out vec3 worldNormal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projMatrix;

void main() {
   worldPosition = vec3(modelMatrix * vec4(objPosition, 1.0f));
   mat3 normalMatrix = transpose(inverse(mat3(modelMatrix)));
   worldNormal = normalize(normalMatrix * normalize(objPosition));
   gl_Position = projMatrix * viewMatrix * vec4(worldPosition, 1.0f);
   //gl_Position = vec4(position, 1.0);
   col = color;
}