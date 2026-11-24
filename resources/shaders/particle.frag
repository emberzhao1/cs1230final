#version 330 core

in vec3 fragWorldPos;
in vec3 fragWorldNormal;

uniform vec4 waterColor;
uniform vec3 lightDir;

out vec4 fragColor;

void main(){
    // renormalize interpolated surface normal
    vec3 N = normalize(fragWorldNormal);
    vec3 L = normalize(lightDir);

    // compute lambertian diffuse component with an ambient floor (0.2
    float diffuse = max(dot(N,L), 0.2);

    // apply diffuse factor to RGB while preseving alpha transparency
    fragColor = vec4(waterColor.rgb * diffuse, waterColor.a);
}