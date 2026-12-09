#version 330 core
out vec4 FragColor;

uniform float exposure;
uniform float decay;
uniform float density;
uniform float weight;
uniform int sample_num;

uniform vec2 light_screen_pos;
uniform sampler2D occlusion;
uniform sampler2D scene;

in vec2 uv_coor;

void main() {

    vec4 scene_color = texture(scene, uv_coor);
    vec4 color = vec4(0.0);

    vec2 delta_tex_coor = uv_coor - light_screen_pos;
    delta_tex_coor *= 1.0 / float(sample_num) * density;
    float illumination_decay = 1.0;

    vec2 uv_frag = uv_coor;

    for (int i = 0; i < sample_num; i++) {
        uv_frag -= delta_tex_coor;

        vec4 sampleColor;

        if (distance(uv_frag, light_screen_pos) < 0.1) {
            sampleColor = vec4(1.0);
        } else if (uv_frag.x < 0 || uv_frag.x > 1 || uv_frag.y < 0 || uv_frag.y > 1) {
            break;
        } else {
            sampleColor = texture(occlusion, uv_frag);
        }

        sampleColor *= illumination_decay * weight;

        color += sampleColor;

        illumination_decay *= decay;
    }

    color *= exposure;
    FragColor = vec4((scene_color.xyz + color.xyz), 1.0);
    // FragColor = vec4(scene_color.rgb, 1.0);
}




// FOR CREP RAYS (BLEND)