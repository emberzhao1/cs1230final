#pragma once
#include <GL/glew.h>

// offscreen rendering & fullscreen (HDR tone mapping, bloom)

class PostProcess {
public:
    void initGL(int width, int height); // quad, shaders, framebuffers
    void resize(int width, int height); // framebuffer textures match window size
    void deleteGL();

    void bindSceneFramebuffer(); // before drawing the scene
    void drawToScreen(GLuint screenFBO, int toneMapMode, float exposure, bool bloomMode, float threshold, int blurAmount); // final pass onto the actual screen

private:
    void makeFramebuffers();
    void deleteFramebuffers();

    GLuint makeColorTexture(); // float texture at the current size
    GLuint renderBloom(float threshold, int blurAmount);
    void drawQuad();

    int m_width = 1;
    int m_height = 1;

    // scene framebuffer: float color texture + depth buffer
    GLuint m_sceneFBO = 0;
    GLuint m_sceneColor = 0;
    GLuint m_sceneDepth = 0;

    // bright framebuffer
    GLuint m_brightFBO = 0;
    GLuint m_brightBuffer = 0;

    // two framebuffers for ping pong blur
    GLuint m_pingpongFBO[2] = {0, 0};
    GLuint m_pingpongBuffer[2] = {0, 0};

    // fullscreen quad
    GLuint m_quadVBO = 0;
    GLuint m_quadVAO = 0;

    GLuint m_screenShader = 0;
    GLuint m_brightShader = 0;
    GLuint m_blurShader = 0;
};