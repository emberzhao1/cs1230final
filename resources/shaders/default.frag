#version 330 core

in vec3 col;

in vec3 worldPosition;
in vec3 worldNormal;

out vec4 fragColor;

uniform float k_a;
uniform float k_d;
uniform float k_s;
uniform float shininess;
uniform vec4 lightPosition;
uniform vec4 worldCameraPosition;
void main() {
   // set your output color to white (i.e. vec4(1.0)). Make sure you get a white circle!
   fragColor = vec4(col, 1.0);
   //set your output color to the absolute value of your world-space normals,
   //          to make sure your normals are correct.
   fragColor = vec4(abs(worldNormal), 1.0);

   // vec3 normal = normalize(worldNormal);
   // vec3 lightDir = normalize(vec3(lightPosition) - worldPosition);
   // float diffuse = k_d * max(0.0, dot(normal, lightDir));
   // vec3 reflectDir = reflect(-lightDir, normal);
   // vec3 viewDir = normalize(vec3(worldCameraPosition) - worldPosition);
   // float specDot = max(0.0, dot(reflectDir, viewDir));
   // float specular = k_s * pow(specDot, shininess);
   // float intensity = k_a + diffuse + specular;

   // fragColor = vec4(vec3(intensity), 1.0);
}
