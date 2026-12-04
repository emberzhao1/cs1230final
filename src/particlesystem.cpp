#include "particlesystem.h"
#include <glm/gtc/matrix_transform.hpp>

void ParticleSystem::spawnParticle(){
    Droplet droplet;
    // 1. determine starting position

    droplet.position = glm::vec3(0.0f, 4.0f, 0.0f); // guess
    // 2. initial velocity
    float rz = ((float)rand() / RAND_MAX - 0.5f) * 0.4f;
    float rx = ((float)rand() / RAND_MAX - 0.5f) * 0.4f;
    droplet.velocity = glm::vec3(0.0f, -m_initialVelocity, 0.0f);
    // 3. initialize acceleration
    droplet.acceleration = glm::vec3(0.0f, m_acceleration, 0.0f);

    // initialize size, lifetime, and active
    droplet.size = 0.1f;
    // droplet.lifetime = 4.0f; // 2 second lifetime
    // droplet.maxLifetime = 4.0f; // during initialization, maxLifetime = lifetime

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
        // droplet.lifetime -= deltaTime;
        // expired droplets
        if (/*droplet.lifetime <= 0.0f || */droplet.position.y <= -0.5f){
            droplet.active = false;
        }
    }

}
void ParticleSystem::setInitialVelocity(float velocity) {
    m_initialVelocity = velocity;
}

void ParticleSystem::setAcceleration(float acceleration) {
    m_acceleration = acceleration;
}

void ParticleSystem::setOpacity(float opacity) {
    m_opacity = opacity;
}
glm::mat4 ParticleSystem::translate(glm::vec3 t){
    glm::mat4 T(1.0f);
    T[0] = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
    T[1] = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
    T[2] = glm::vec4(0.0f, 0.0f, 1.0f, 0.0f);
    T[3] = glm::vec4(t.x, t.y, t.z, 1.0f);

    return T;
}
glm::mat4 ParticleSystem::scale(glm::vec3 s){
    glm::mat4 S(1.0f);
    S[0] = glm::vec4(s.x, 0.0f, 0.0f, 0.0f);
    S[1] = glm::vec4(0.0f, s.y, 0.0f, 0.0f);
    S[2] = glm::vec4(0.0f, 0.0f, s.z, 0.0f);
    S[3] = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

    return S;
}
glm::mat4 ParticleSystem::rotateX(float angleRad){
    float c = std::cos(angleRad);
    float s = std::sin(angleRad);
    glm::mat4 R(1.0f);
    R[0] = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
    R[1] = glm::vec4(0.0f, c, s, 0.0f);
    R[2] = glm::vec4(0.0f, -s, c, 0.0f);
    R[3] = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

    return R;
}
glm::mat4 ParticleSystem::rotateY(float angleRad){
    float c = std::cos(angleRad);
    float s = std::sin(angleRad);
    glm::mat4 R(1.0f);

    R[0] = glm::vec4(c, 0.0f, -s, 0.0f);
    R[1] = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
    R[2] = glm::vec4(s, 0.0f, c, 0.0f);
    R[3] = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

    return R;
}
glm::mat4 ParticleSystem::rotateZ(float angleRad){
    float c = std::cos(angleRad);
    float s = std::sin(angleRad);
    glm::mat4 R(1.0f);

    R[0] = glm::vec4(c, s, 0.0f, 0.0f);
    R[1] = glm::vec4(-s, c, 0.0f, 0.0f);
    R[2] = glm::vec4(0.0f, 0.0f, 1.0f, 0.0f);

    return R;
}

void ParticleSystem::renderParticles(GLuint particleShader, GLuint sphereVAO, const glm::mat4& viewMatrix, const glm::mat4& projMatrix, int sphereVertexCount){
    // enable alpha blending for translucent water
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    // activate particle shader
    glUseProgram(particleShader);

    // get uniform locations
    //GLint modelLoc = glGetUniformLocation(particleShader, "model");
    GLint viewLoc = glGetUniformLocation(particleShader, "view");
    GLint projLoc = glGetUniformLocation(particleShader, "proj");
    GLint colorLoc = glGetUniformLocation(particleShader, "waterColor");
    GLint lightDirLoc = glGetUniformLocation(particleShader, "lightDir");
    GLint camLoc = glGetUniformLocation(particleShader, "worldCameraPos");

    glm::vec3 cameraPos = glm::vec3(glm::inverse(viewMatrix)[2]);

    // upload frame-level uniforms
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, &viewMatrix[0][0]);
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, &projMatrix[0][0]);
    glUniform4f(colorLoc, 0.2f, 0.6f, 1.0f, m_opacity); // blue with 15% opacity
    glUniform3f(lightDirLoc, 0.5f, 1.0f, 0.5f);
    glUniform3f(camLoc, cameraPos.x, cameraPos.y, cameraPos.z);

    // vector to hold all active droplets
    std::vector<glm::mat4> instanceMatrices;

    // build a matrix for each active droplet
    glm::mat4 S = scale(glm::vec3(0.01f, 0.1f, 0.01f));
    for (Droplet& droplet: m_droplets){
        if (!droplet.active){
            continue;
        }
        glm::mat4 T = translate(droplet.position);
        glm::mat4 model = T * S;

        instanceMatrices.push_back(model);
    }

    // upload the matrices to the instance VBO
    // bind sphere VAO
    glBindVertexArray(sphereVAO);

    if (m_instanceVBO == 0){ // creates instance VBO for first time being rendered
        glGenBuffers(1,&m_instanceVBO);
    }

    // make it the current array buffer
    glBindBuffer(GL_ARRAY_BUFFER, m_instanceVBO);

    glBufferData(GL_ARRAY_BUFFER, instanceMatrices.size() * sizeof(glm::mat4), instanceMatrices.data(), GL_DYNAMIC_DRAW);

    // for each column in the model matrix
    for (int i = 0; i < 4; i++){ // locations 2-5 since sphere VAO uses location 0 and 1 already
        glEnableVertexAttribArray(2 + i);
        glVertexAttribPointer(2 + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(sizeof(glm::vec4) * i));

        // this tells opengl to advance the next matrix once per instance instead of once per vertex (every matrix has its own instance)
        glVertexAttribDivisor(2 + i, 1);
    }

    // draw all active droplets
    glDrawArraysInstanced(GL_TRIANGLES, 0, sphereVertexCount, static_cast<GLsizei>(instanceMatrices.size()));

    // OLD ITERATIVE APPROACH
    // // for constant sizes
    // glm::mat4 S = scale(glm::vec3(0.01f, 0.1f, 0.01f));

    // for (Droplet& droplet: m_droplets){
    //     if (!droplet.active){
    //         continue;
    //     }
    //     glm::mat4 T = translate(droplet.position);
    //     // create a model matrix M = T * S
    //     glm::mat4 model = T * S;
    //     // send model matrix to shader
    //     glUniformMatrix4fv(modelLoc, 1, GL_FALSE, &model[0][0]);
    //     // draw droplet
    //     glDrawArrays(GL_TRIANGLES, 0, sphereVertexCount);
    // }

    // clean up openGL state
    glBindVertexArray(0);
    glUseProgram(0);
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
}

void ParticleSystem::cleanUp(){
    if (m_instanceVBO != 0){
        glDeleteBuffers(1, &m_instanceVBO);
        m_instanceVBO = 0;
    }
}