#version 330 core

in vec4 world_spa_norm;
in vec4 world_spa_pos;

out vec4 fragColor;


uniform vec4 cam_poss;


uniform vec4 light_color[8];
uniform float light_type[8];
uniform vec4 light_pos[8];
uniform vec4 lightdir[8];
uniform vec4 attenuation[8];
uniform float penumbra[8];
uniform float angle[8];
uniform int light_count;

uniform sampler2D shadowmap[8];
uniform mat4 lightMatrices[8];


// OBJ STUFF
in vec2 uv_coor;
in vec3 ambient_obj;
in vec3 diffuse_obj;
in vec3 specular_obj;
in float shiny_obj;
in float yes_texture_obj;
 
void main() {
    // Remember that you need to renormalize vectors here if you want them to be normalized

    vec4 w_norm = normalize(world_spa_norm);

    // OBJ STUFF
    vec4 illumination = vec4(ambient_obj, 1.0);
    vec4 diffuse_term = vec4(diffuse_obj, 1.0);
    vec4 specular_term = vec4(specular_obj, 1.0);
    vec4 cam_dir = normalize(cam_poss - world_spa_pos);

    for (int i = 0; i < light_count; ++i) {
        vec4 light_dir = normalize(light_pos[i] - world_spa_pos);

        if (light_type[i] == 1.0) {
            // directional
            light_dir = -normalize(lightdir[i]);
        }

        vec4 diffuse_comp = vec4(diffuse_term * clamp(dot(w_norm, light_dir), 0, 1));

        vec4 specular_comp;
        if (shiny_obj == 0.0) {
            specular_comp = vec4(0.0, 0.0, 0.0, 0.0);
        } else {
            specular_comp = vec4(specular_term * pow(clamp(dot(reflect(-light_dir, w_norm), cam_dir), 0, 1), shiny_obj));
        }

        float fatt = 0.0;

        if (light_type[i] == 1.0) {
            // directional
            fatt = 1.0f;
        } else {
            float dist = distance(light_pos[i], world_spa_pos);
            fatt = max(min(1.0, 1.0 / (attenuation[i][0] + (attenuation[i][1] * dist) + (attenuation[i][2] * dist * dist))), 0.0);
        }

        vec4 light_intensity = light_color[i];

        if (light_type[i] == 2.0) {
            // spotlight
           float x = acos(clamp(dot(normalize(lightdir[i]), -light_dir), -1.0, 1.0));
           // in radians
            if (x > angle[i]) {
                light_intensity = vec4(0.0);
            }
            if (penumbra[i] > 0.0001 && x > (angle[i] - penumbra[i]) && x <= angle[i]) {
                float falloff = -2 * pow(((x - angle[i] + penumbra[i]) / (penumbra[i])), 3) + 3 * pow(((x - angle[i] + penumbra[i]) / penumbra[i]), 2);

                light_intensity = light_color[i] * (1 - falloff);
            }
        }

        // SHADOW STUFF HERE
        vec4 light_spa = lightMatrices[i] * world_spa_pos;
        vec3 light_coor = light_spa.xyz / light_spa.w; // perspective divide
        light_coor = (light_coor * 0.5) + 0.5;
        float curDepth = light_coor.z;

        float shadow = 0.0;
        float bias = max(0.05 * (1.0 - dot(w_norm, light_dir)), 0.005);
        vec2 texSize = 1.0 / textureSize(shadowmap[i], 0);
        for(int x = -1; x <= 1; ++x) {
            for(int y = -1; y <= 1; ++y) {
                float pcfDepth = texture(shadowmap[i],light_coor.xy + vec2(x, y) * texSize).r;
                shadow += curDepth - bias > pcfDepth ? 1.0 : 0.0;
            }
        }

        shadow /= 9.0;

        // float closestDepth = texture(shadowmap[i], light_coor.xy).r;
        // float bias = max(0.05 * (1.0 - dot(w_norm, light_dir)), 0.005);
        // float shadow = curDepth - bias > closestDepth ? 1.0 : 0.0;

        illumination += (1.0 - shadow) * fatt * light_intensity * (diffuse_comp + specular_comp);
    }
    fragColor = illumination;

}



// RENDER SCENE NORMALLY