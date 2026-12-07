#include "depth.h"
#include <cmath>
#include <iostream>
#include <algorithm>


// assume FBO already generated
// GLuint m_depthFBO;
// glGenFrameBuffers(1, &m_depthFBO);



void makeDepth(GLuint& depth_map, size_t i, float map_width, float map_height) {
    glGenTextures(1, &depth_map);
    glActiveTexture(GL_TEXTURE0 + static_cast<GLenum>(i));

    glBindTexture(GL_TEXTURE_2D, depth_map);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, map_width, map_height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    // float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    // glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);   // BORDER -> makes it so that anything outside depthmap [0,1] range will have shaodw 0 -> MAY EDIT later if don't want -> NVM TAKE IT OUTTTTT MESSING IT UP

    glBindTexture(GL_TEXTURE_2D, 0);  
}


glm::mat4 calculateLightMatrix(SceneLightData light, Camera camera) {

    glm::mat4 lightMatrix;
    glm::mat4 lightViewMatrix;

    switch (light.type) {
        case LightType::LIGHT_POINT: { // POINT LIGHTS NOT YET IMPLEMENTED (I took the L on this one😔)
            //
            lightMatrix = glm::mat4(1.0f);
            return lightMatrix;
            break; 
        }
        case LightType::LIGHT_DIRECTIONAL: {
            // orthogonal

            glm::vec3 new_pos = glm::vec3( 0.0f, 0.0f,  0.0f) - (5.0f * glm::normalize(glm::vec3(light.dir)));

            glm::vec4 new_look = glm::vec4(glm::normalize(glm::vec3(0.0f, 0.0f, 0.0f) - new_pos), 0.0f);

            glm::vec4 new_up = glm::vec4(glm::cross(glm::vec3(new_look), glm::vec3(new_look + glm::vec4(1.0f, 0.0f, 0.0f, 0.0f))), 0.0f);

            lightViewMatrix = camera.calcViewMatrix(new_look, new_up, glm::vec4(new_pos, 1.0f));

            break;
        }
        case LightType::LIGHT_SPOT: {

            glm::vec4 new_look = glm::vec4(glm::normalize(glm::vec3(0.0f, 0.0f, 0.0f) - glm::vec3(light.pos)), 0.0f);

            glm::vec4 new_up = glm::vec4(glm::cross(glm::vec3(new_look), glm::vec3(new_look + glm::vec4(1.0f, 0.0f, 0.0f, 0.0f))), 0.0f);

            lightViewMatrix = camera.calcViewMatrix(new_look, new_up, light.pos);

            break;
        }
    }

    // calculations for taking corners of frustum and transforming them into light space and then determining new frustum for light camera
    glm::vec4 corner1n = camera.clipToLight(glm::vec4(-1.0f, -1.0f, -1.0f, 1.0f), lightViewMatrix);
    glm::vec4 corner2n = camera.clipToLight(glm::vec4(-1.0f, 1.0f, -1.0f, 1.0f), lightViewMatrix);
    glm::vec4 corner3n = camera.clipToLight(glm::vec4(1.0f, -1.0f, -1.0f, 1.0f), lightViewMatrix);
    glm::vec4 corner4n = camera.clipToLight(glm::vec4(1.0f, 1.0f, -1.0f, 1.0f), lightViewMatrix);

    glm::vec4 corner1f = camera.clipToLight(glm::vec4(-1.0f, -1.0f, 1.0f, 1.0f), lightViewMatrix);
    glm::vec4 corner2f = camera.clipToLight(glm::vec4(-1.0f, 1.0f, 1.0f, 1.0f), lightViewMatrix);
    glm::vec4 corner3f = camera.clipToLight(glm::vec4(1.0f, -1.0f, 1.0f, 1.0f), lightViewMatrix);
    glm::vec4 corner4f = camera.clipToLight(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), lightViewMatrix);

    float max_x = std::max({corner1n[0], corner2n[0], corner3n[0], corner4n[0], corner1f[0], corner2f[0], corner3f[0], corner4f[0]});
    float min_x = std::min({corner1n[0], corner2n[0], corner3n[0], corner4n[0], corner1f[0], corner2f[0], corner3f[0], corner4f[0]});

    float max_y = std::max({corner1n[1], corner2n[1], corner3n[1], corner4n[1], corner1f[1], corner2f[1], corner3f[1], corner4f[1]});
    float min_y = std::min({corner1n[1], corner2n[1], corner3n[1], corner4n[1], corner1f[1], corner2f[1], corner3f[1], corner4f[1]});

    float max_z = std::abs(std::max({corner1n[2], corner2n[2], corner3n[2], corner4n[2], corner1f[2], corner2f[2], corner3f[2], corner4f[2]}));
    float min_z = std::abs(std::min({corner1n[2], corner2n[2], corner3n[2], corner4n[2], corner1f[2], corner2f[2], corner3f[2], corner4f[2]}));

    float lightNearPlane = (max_z > min_z) ? min_z : max_z;
    float lightFarPlane = (max_z > min_z) ? max_z : min_z;

    glm::mat4 lightProjection = glm::ortho(min_x, max_x, min_y, max_y, lightNearPlane, lightFarPlane);

    lightMatrix = lightProjection * lightViewMatrix;

    return lightMatrix;

}