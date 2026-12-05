#version 330 core
layout (location = 0) in vec3 obj_pos;

uniform mat4 lightSpaceMatrix;
uniform mat4 model; // object ctm
uniform mat4 MVP;


void main()
{
    gl_Position = lightSpaceMatrix * model * vec4(obj_pos, 1.0);
}  



// RENDER DEPTH MAPS FOR UP TO 8 LIGHTS IN SCENE