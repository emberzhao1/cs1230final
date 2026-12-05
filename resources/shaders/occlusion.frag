#version 330 core
out vec4 FragColor;

in vec4 world_spa_pos;
in vec4 world_spa_norm;

uniform sampler2D shadow;
uniform mat4 lightSpaceMatrix;
uniform vec4 light_pos; // in world space




void main()
{       
    vec4 w_norm = normalize(world_spa_norm);
    vec4 light_dir = normalize(light_pos - world_spa_pos);

    vec4 light_spa = lightSpaceMatrix * world_spa_pos;
    vec3 light_coor = light_spa.xyz / light_spa.w; // perspective divide
    light_coor = (light_coor * 0.5) + 0.5;

    if (light_coor.x < 0.0 || light_coor.x > 1.0 ||
    light_coor.y < 0.0 || light_coor.y > 1.0 ||
    light_coor.z < 0.0 || light_coor.z > 1.0) {
        FragColor = vec4(0.0, 0.0, 0.0, 1.0);
        return;
    }

    

    float curDepth = light_coor.z;

    float bias = max(0.05 * (1.0 - dot(w_norm, light_dir)), 0.005);
    vec2 texSize = 1.0 / textureSize(shadow, 0);
    
    float closestDepth = texture(shadow, light_coor.xy).r;
    bool occlude = curDepth - bias > closestDepth ? true : false;

    if (occlude) {
        FragColor = vec4(0.0, 0.0, 0.0, 1.0);
    } else {
        FragColor = vec4(1.0, 1.0, 1.0, 1.0);
    }
}



// RENDER OCCLUSION MASK