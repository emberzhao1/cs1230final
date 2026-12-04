#pragma once
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>

class ParticleSystem
{
public:
    struct Droplet {
        glm::vec3 position{0.0f};
        glm::vec3 velocity{0.0f};
        glm::vec3 acceleration{0.0f};

        // float lifetime{0.0f};
        // float maxLifetime{0.0f};

        float size = 0.0f;

        bool active = false;
    };
    // creating and initializing new droplets
    void spawnParticle();
    // updating every droplets physical properties
    void updateParticles(float deltaTime); // update how much time has passed since the previous frame
    // drawing all active droplets using OpenGL
    void renderParticles(GLuint particleShader, GLuint sphereVAO, const glm::mat4& viewMatrix, const glm::mat4& projMatrix, int sphereVertexCount);
    void setInitialVelocity(float velocity);
    void setAcceleration(float acceleration);
    void setOpacity(float opacity);
    void cleanUp();
private:
    std::vector<Droplet> m_droplets;
    glm::mat4 translate(glm::vec3 t);
    glm::mat4 scale(glm::vec3 s);
    glm::mat4 rotateX(float angleRad);
    glm::mat4 rotateY(float angleRad);
    glm::mat4 rotateZ(float angleRad);

    float m_initialVelocity = 1.5f;
    float m_acceleration = -9.81f;
    float m_opacity = 0.15f;

    // stores the transformation matrix for each droplet
    GLuint m_instanceVBO = 0;
};
