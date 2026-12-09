#include "postprocess.h"
#include "utils/shaderloader.h"
#include <vector>
#include <iostream>

void PostProcess::initGL(int width, int height) {
    // two triangles covering the whole screen
    // each vertex = position & uv

    std::vector<GLfloat> quad = {
        -1.f,  1.f,   0.f, 1.f,   // top left
        -1.f, -1.f,   0.f, 0.f,   // bottom left
        1.f, -1.f,   1.f, 0.f,   // bottom right
        -1.f,  1.f,   0.f, 1.f,   // top left
        1.f, -1.f,   1.f, 0.f,   // bottom right
        1.f,  1.f,   1.f, 1.f    // top right
    };

    glGenBuffers(1, &m_quadVBO);
    glBindBuffer(GL_ARRAY_BUFFER, m_quadVBO);
    glBufferData(GL_ARRAY_BUFFER, quad.size() * sizeof(GLfloat), quad.data(), GL_STATIC_DRAW);

    glGenVertexArrays(1, &m_quadVAO);
    glBindVertexArray(m_quadVAO);
    glEnableVertexAttribArray(0); // position attribute
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(1); // uv attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(GLfloat), reinterpret_cast<void*>(2 * sizeof(GLfloat)));
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    m_screenShader = ShaderLoader::createShaderProgram(":/resources/shaders/fullscreen.vert", ":/resources/shaders/tonemap.frag");
    m_brightShader = ShaderLoader::createShaderProgram(":/resources/shaders/fullscreen.vert", ":/resources/shaders/bloom_bright.frag");
    m_blurShader = ShaderLoader::createShaderProgram(":/resources/shaders/fullscreen.vert", ":/resources/shaders/bloom_blur.frag");

    m_width = width;
    m_height = height;
    makeFramebuffers();
}

GLuint PostProcess::makeColorTexture() {
    // float texture so values above 1 are kept
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_width, m_height, 0, GL_RGBA, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);
    return texture;
}

void PostProcess::makeFramebuffers() {
    // scene framebuffer: color + depth
    glGenFramebuffers(1, &m_sceneFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, m_sceneFBO);
    m_sceneColor = makeColorTexture();
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_sceneColor, 0);

    glGenRenderbuffers(1, &m_sceneDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, m_sceneDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, m_width, m_height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_sceneDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr << "Scene framebuffer not complete" << std::endl;
    }

    // bright framebuffer
    glGenFramebuffers(1, &m_brightFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, m_brightFBO);
    m_brightBuffer = makeColorTexture();
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_brightBuffer, 0);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr << "Bright framebuffer not complete" << std::endl;
    }

    // ping pong framebuffers (color only)
    for (int i = 0; i < 2; i++) {
        glGenFramebuffers(1, &m_pingpongFBO[i]);
        glBindFramebuffer(GL_FRAMEBUFFER, m_pingpongFBO[i]);
        m_pingpongBuffer[i] = makeColorTexture();
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_pingpongBuffer[i], 0);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            std::cerr << "Pingpong framebuffer " << i << " not complete" << std::endl;
        }
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void PostProcess::deleteFramebuffers() {
    glDeleteFramebuffers(1, &m_sceneFBO);
    glDeleteTextures(1, &m_sceneColor);
    glDeleteRenderbuffers(1, &m_sceneDepth);
    glDeleteFramebuffers(1, &m_brightFBO);
    glDeleteTextures(1, &m_brightBuffer);
    glDeleteFramebuffers(2, m_pingpongFBO);
    glDeleteTextures(2, m_pingpongBuffer);
}

void PostProcess::resize(int width, int height) {
    m_width = width;
    m_height = height;
    deleteFramebuffers();
    makeFramebuffers();
}

void PostProcess::deleteGL() {
    deleteFramebuffers();
    glDeleteBuffers(1, &m_quadVBO);
    glDeleteVertexArrays(1, &m_quadVAO);
    glDeleteProgram(m_screenShader);
    glDeleteProgram(m_brightShader);
    glDeleteProgram(m_blurShader);
}

void PostProcess::bindSceneFramebuffer() {
    glBindFramebuffer(GL_FRAMEBUFFER, m_sceneFBO);
    glViewport(0, 0, m_width, m_height);
}

void PostProcess::drawQuad() {
    glBindVertexArray(m_quadVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

GLuint PostProcess::renderBloom(float threshold, int blurAmount) {
    glViewport(0, 0, m_width, m_height);
    glActiveTexture(GL_TEXTURE0);

    // extract bright parts (scene texture to bright framebuffer)
    glBindFramebuffer(GL_FRAMEBUFFER, m_brightFBO);
    glUseProgram(m_brightShader);
    glBindTexture(GL_TEXTURE_2D, m_sceneColor);
    glUniform1i(glGetUniformLocation(m_brightShader, "sceneTexture"), 0);
    glUniform1f(glGetUniformLocation(m_brightShader, "threshold"), threshold);
    drawQuad();

    // blur the bright texture with pingpong framebuffeers
    glUseProgram(m_blurShader);
    glUniform1i(glGetUniformLocation(m_blurShader, "image"), 0);
    bool horizontal = true;
    bool firstIteration = true;
    for (int i = 0; i < blurAmount; i++) {
        glBindFramebuffer(GL_FRAMEBUFFER, m_pingpongFBO[horizontal]);
        glUniform1i(glGetUniformLocation(m_blurShader, "horizontal"), horizontal);
        glBindTexture(GL_TEXTURE_2D, firstIteration ? m_brightBuffer : m_pingpongBuffer[!horizontal]);
        drawQuad();
        horizontal = !horizontal;
        firstIteration = false;
    }

    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
    return m_pingpongBuffer[!horizontal];
}

void PostProcess::drawToScreen(GLuint screenFBO, int toneMapMode, float exposure, bool bloomMode, float threshold, int blurAmount) {
    GLuint bloomBlur = 0;
    if (bloomMode) {
        bloomBlur = renderBloom(threshold, blurAmount);
    }

    glBindFramebuffer(GL_FRAMEBUFFER, screenFBO);
    glViewport(0, 0, m_width, m_height);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(m_screenShader);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_sceneColor);
    glUniform1i(glGetUniformLocation(m_screenShader, "sceneTexture"), 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, bloomBlur);
    glUniform1i(glGetUniformLocation(m_screenShader, "bloomBlur"), 1);

    glUniform1i(glGetUniformLocation(m_screenShader, "bloomMode"), bloomMode);
    glUniform1i(glGetUniformLocation(m_screenShader, "toneMapMode"), toneMapMode);
    glUniform1f(glGetUniformLocation(m_screenShader, "exposure"), exposure);

    drawQuad();

    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}