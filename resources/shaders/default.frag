#version 330 core

in vec3 col;

in vec3 worldPosition;
in vec3 worldNormal;

out vec4 fragColor;

uniform float ka;
uniform float kd;
uniform float ks;

uniform vec4 cAmbient;
uniform vec4 cDiffuse;
uniform vec4 cSpecular;
uniform float shininess;

// uniform vec4 lightColor;
// uniform vec4 lightPosition;
uniform vec4 worldCameraPosition;

struct Light {
   int type; // 0 = direction, 1 = point, 2 = spot
   vec4 color;
   vec4 position; // world space position
   vec4 direction; // world space direction
   vec3 function; // attenuation coefficients
   float angle;
   float penumbra;
};

// uniform array and active count
uniform Light lights[8];
uniform int numLights;

float attenuation(vec3 function, float d){
   float att = function.x + function.y * d + function.z * (d * d);
   return min(1.0, 1.0/att);
}

float falloff(vec4 lightDir, vec3 surfaceToLight, float angle, float penumbra){
   // angle between light direction vector and direction towards fragment
   vec3 dSpot = normalize(vec3(lightDir));
   vec3 dirToFrag = -surfaceToLight;
   float dotProduct = clamp(dot(dSpot, dirToFrag), -1.0, 1.0);
   float currAngle = acos(dotProduct);

   float theta_outer = angle;
   float theta_inner = angle - penumbra;

   if (currAngle <= theta_inner){
      return 1.0; // full
   } else if (currAngle >= theta_outer){
      return 0.0; // none
   } else {
      // falloff function
      float x = (currAngle - theta_inner) / (theta_outer - theta_inner);
      return 1.0 - (3.0 * x * x - 2.0 * x * x * x);
   }
}
void main() {
   vec3 normal = normalize(worldNormal);
   vec3 viewDir = normalize(vec3(worldCameraPosition) - worldPosition);

   vec4 totalDiffuse = vec4(0.0);
   vec4 totalSpecular = vec4(0.0);

   for (int i = 0; i < numLights; i++){
      Light light = lights[i];
      vec3 lightDir;
      float fatt = 1.0;
      float fspot = 1.0;
      if (light.type == 1){ // directional
         lightDir = normalize(vec3(-light.direction));
         fatt = 1.0;
         fspot = 1.0;
      }else if (light.type == 0){ // point
         vec3 lightPos = vec3(light.position);
         vec3 dirToLight = lightPos - worldPosition;
         float dist = length(dirToLight);
         lightDir = normalize(dirToLight);

         fatt = attenuation(light.function, dist);
         fspot = 1.0;

      }else{ // spot
         vec3 lightPos = vec3(light.position);
         vec3 dirToLight = lightPos - worldPosition;
         float dist = length(dirToLight);
         lightDir = normalize(dirToLight);

         fatt = attenuation(light.function, dist);
         fspot = falloff(light.direction, lightDir, light.angle, light.penumbra);
      }
      float nDotL = max(0.0, dot(normal, lightDir));
      vec4 diffuse = kd * cDiffuse * nDotL;

      vec3 reflectDir = reflect(-lightDir, normal);
      float specDot = max(0.0, dot(reflectDir, viewDir));
      float specularFactor = (nDotL > 0.0 && shininess > 0.0) ? pow(specDot, shininess) : 0.0;
      vec4 specularColor = ks * cSpecular * specularFactor;

      totalDiffuse += fatt * fspot * light.color * diffuse;
      totalSpecular += fatt * fspot * light.color * specularColor;

      //fragColor = vec4(diffuse, 1.0);
      // return;
   }

   vec4 ambient = ka * cAmbient;
   vec4 finalColor = ambient + totalDiffuse + totalSpecular;
   fragColor = vec4(finalColor.rgb, 1.0);

   //fragColor = cDiffuse;
}

