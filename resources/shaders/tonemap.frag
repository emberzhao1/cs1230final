#version 330 core

in vec2 fragUV;
uniform sampler2D sceneTexture;
uniform sampler2D bloomBlur;
uniform bool bloomMode;
uniform int toneMapMode; // 0=off (plain clamping as in prj 5); 1 = Reinhard, 2 = exposure
uniform float exposure;
out vec4 fragColor;

void main() {
    vec3 hdrColor = texture(sceneTexture, fragUV).rgb;
    if (bloomMode) {
        hdrColor += texture(bloomBlur, fragUV).rgb; // additive blending
    }

    // tone mapping
    vec3 color = hdrColor;

    if (toneMapMode == 1) {
        // reinhard
        color = hdrColor / (hdrColor + vec3(1.0));
    } else if (toneMapMode == 2) {
        // exposure 1 - e^(-color * exposure)
        color = vec3(1) - exp(-hdrColor * exposure);
    }

    if (toneMapMode != 0) {
        // gamma correction
        // color = pow(color, vec3(1.0 / 2.2));
    }

    fragColor = vec4(color, 1.0);
}