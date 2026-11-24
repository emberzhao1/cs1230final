#include "particlesystem.h"
#include <glm/gtc/matrix_transform.hpp>

void ParticleSystem::spawnParticle(){
    Droplet droplet;
    // 1. determine starting position

    droplet.position = glm::vec3(0.0f, 4.0f, 0.0f); // guess
    // 2. initial velocity
    float rz = ((float)rand() / RAND_MAX - 0.5f) * 0.2f;
    float rx = ((float)rand() / RAND_MAX - 0.5f) * 0.2f;
    droplet.velocity = glm::vec3(rx, -1.0f, rz);
    // 3. initialize acceleration
    droplet.acceleration = glm::vec3(0.0f, -9.81f, 0.0f);

    // initialize size, lifetime, and active
    droplet.size = 0.1f;
    droplet.lifetime = 2.0f; // 2 second lifetime
    droplet.maxLifetime = 2.0f; // during initialization, maxLifetime = lifetime

    droplet.active = true;

    m_droplets.push_back(droplet);
}

void ParticleSystem::updateParticles(float deltaTime){
    // visit each droplet
    for (Droplet &droplet: m_droplets){
        // skip inactive droplets
        if (!droplet.active){
            continue;
        }
        // update velocity with acceleration
        droplet.velocity += droplet.acceleration * deltaTime;
        // update position
        droplet.position += droplet.velocity * deltaTime;
        // update lifetime
        droplet.lifetime -= deltaTime;
        // expired droplets
        if (droplet.lifetime <= 0.0f){
            droplet.active = false;
        }
    }

}

void ParticleSystem::renderParticles(GLuint particleShader, GLuint sphereVAO, const glm::mat4& viewMatrix, const glm::mat4& projMatrix, int sphereVertexCount){
    // enable alpha blending for translucent water
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // activate particle shader
    glUseProgram(particleShader);

    // get uniform locations
    GLint modelLoc = glGetUniformLocation(particleShader, "model");
    GLint viewLoc = glGetUniformLocation(particleShader, "view");
    GLint projLoc = glGetUniformLocation(particleShader, "proj");
    GLint colorLoc = glGetUniformLocation(particleShader, "waterColor");
    GLint lightDirLoc = glGetUniformLocation(particleShader, "lightDir");

    // upload frame-level uniforms
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &viewMatrix[0][0]);
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projMatrix[0][0]);
    glUniform4f(colorLoc, 0.2f, 0.6f, 1.0f, 0.6f); // blue with 60% opacity
    glUniform3f(lightDirLoc, 0.5f, 1.0f, 0.5f);

    // bind sphere VAO
    glBindVertexArray(sphereVAO);

    for (Droplet& droplet: m_droplets){
        if (!droplet.active){
            continue;
        }

        // create a model matrix M = T * S
        glm::mat4 model = glm::translate(glm::mat4(1.0f), droplet.position) * glm::scale(glm::mat4(1.0f), glm::vec3(droplet.size));
        // send model matrix to shader
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, &model[0][0]);
        // draw droplet
        glDrawArrays(GL_TRIANGLES, 0, sphereVertexCount);
    }

    // clean up openGL state
    glBindVertexArray(0);
    glUseProgram(0);
    glDisable(GL_BLEND);
}