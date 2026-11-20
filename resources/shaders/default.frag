#version 330 core

// inputs passed from the vertex shader
in vec3 col;
in vec3 worldPosition; // fragment position in world space
in vec3 worldNormal; // surfacec normal in world space

// final fragmet output color
out vec4 fragColor;

// phong lighting coefficients
uniform float ka;
uniform float kd;
uniform float ks;

// material properties
uniform vec4 cAmbient;
uniform vec4 cDiffuse;
uniform vec4 cSpecular;
uniform float shininess;

// camera position in world space to calculate view direction
uniform vec4 worldCameraPosition;

// structure containing the properties of a light source
struct Light {
   int type; // 1 = direction, 0 = point, 2 = spot
   vec4 color;
   vec4 position; // world space position
   vec4 direction; // world space direction
   vec3 function; // attenuation coefficients
   float angle;
   float penumbra;
};

// array of light sources and the number of active lights in the scene
uniform Light lights[8];
uniform int numLights;

// attentuation calculation helper function
float attenuation(vec3 function, float d){
   float att = function.x + function.y * d + function.z * (d * d);
   return min(1.0, 1.0/att);
}

// spot light falloff calculation helper function
float falloff(vec4 lightDir, vec3 surfaceToLight, float angle, float penumbra){
   // angle between light direction vector and direction towards fragment
   vec3 dSpot = normalize(vec3(lightDir));
   vec3 dirToFrag = -surfaceToLight;
   float dotProduct = clamp(dot(dSpot, dirToFrag), -1.0, 1.0);
   float currAngle = acos(dotProduct);

   float theta_outer = angle;
   float theta_inner = angle - penumbra;

   if (currAngle <= theta_inner){
      return 1.0; // full intensity
   } else if (currAngle >= theta_outer){
      return 0.0; // no intensity
   } else {
      // falloff function
      float x = (currAngle - theta_inner) / (theta_outer - theta_inner);
      return 1.0 - (3.0 * x * x - 2.0 * x * x * x);
   }
}
void main() {
   // normalize surface normal and calculate the direction from fragment toward the camera
   vec3 normal = normalize(worldNormal);
   vec3 viewDir = normalize(vec3(worldCameraPosition) - worldPosition);

   vec4 totalDiffuse = vec4(0.0);
   vec4 totalSpecular = vec4(0.0);

   // calculate lighting contribution of each active light source
   for (int i = 0; i < numLights; i++){
      Light light = lights[i];
      vec3 lightDir;
      float fatt = 1.0;
      float fspot = 1.0;
      if (light.type == 1){ // directional light
         lightDir = normalize(vec3(-light.direction));
      }else { // point & spot light
         // use vector from the fragment to the light source
         vec3 lightPos = vec3(light.position);
         vec3 dirToLight = lightPos - worldPosition;
         float dist = length(dirToLight);
         lightDir = normalize(dirToLight);

         // calculate attenuation
         fatt = attenuation(light.function, dist);
         if (light.type == 2){ // spot light factors in falloff
         // calculate falloff
         fspot = falloff(light.direction, lightDir, light.angle, light.penumbra);
         }
      }
      // diffuse - how much light reaches the surface based on the angle between the normal and light direction
      float nDotL = max(0.0, dot(normal, lightDir));
      vec4 diffuse = kd * cDiffuse * nDotL;

      // specular - reflected light direction compared to direction toward the camera
      vec3 reflectDir = reflect(-lightDir, normal);
      float specDot = max(0.0, dot(reflectDir, viewDir));
      // only calculate specular highlights when surface faces the light and material have a positive shininess value
      float specularFactor = (nDotL > 0.0 && shininess > 0.0) ? pow(specDot, shininess) : 0.0;
      vec4 specularColor = ks * cSpecular * specularFactor;

      totalDiffuse += fatt * fspot * light.color * diffuse;
      totalSpecular += fatt * fspot * light.color * specularColor;
   }

   // ambient
   vec4 ambient = ka * cAmbient;

   // combine ambient, diffuse and specular into final fragment color
   vec4 finalColor = ambient + totalDiffuse + totalSpecular;
   fragColor = vec4(finalColor.rgb, 1.0);
}

