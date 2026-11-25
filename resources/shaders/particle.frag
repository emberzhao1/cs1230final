#version 330 core

in vec3 fragWorldPos;
in vec3 fragWorldNormal;

uniform vec4 waterColor;
uniform vec3 lightDir;
uniform vec3 worldCameraPos;

out vec4 fragColor;

void main(){
    // renormalize interpolated surface normal
    vec3 N = normalize(fragWorldNormal);
    vec3 L = normalize(lightDir);
    vec3 V = normalize(worldCameraPos - fragWorldPos); // surface to camera vector

    // compute lambertian diffuse component with an ambient floor (0.15)
    float diffuse = max(dot(N,L), 0.15);

    // Blinn-Phong
    vec3 H = normalize( L + V);
    float shininess = 128.0; // high shininess for glassy reflection
    float spec = pow(max(dot(N,H), 0.0), shininess);
    vec3 specularHighlight = vec3(1.0) * spec; // pure white glint

    // fresnel appreximation
    float fresnel = pow(1.0 - max(dot(N,V), 0.0), 3.0);
    float dynamicAlpha = waterColor.a + (0.85 - waterColor.a) * fresnel;

    vec3 baseColor = (waterColor.rgb * diffuse) + (vec3(0.4) * fresnel);
    vec3 finalColor = baseColor + specularHighlight;

    // apply diffuse factor to RGB while preseving alpha transparency
    fragColor = vec4(finalColor, dynamicAlpha);
}