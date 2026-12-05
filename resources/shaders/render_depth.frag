#version 330 core
out vec4 FragColor;
  
in vec2 shadow_uv;

uniform sampler2D shadows;

void main()
{             
    float depthValue = texture(shadows, shadow_uv).r;
    FragColor = vec4(vec3(depthValue), 1.0);
}  




// RENDER SINGLE DEPTH MAP (for debug purposes)