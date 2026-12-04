#pragma once

// Defined before including GLEW to suppress deprecation messages on macOS
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif
#include <GL/glew.h>
#include <glm/glm.hpp>

#include <unordered_map>
#include <QElapsedTimer>
#include <QOpenGLWidget>
#include <QTime>
#include <QTimer>

#include "utils/sceneparser.h"
#include "camera/camera.h"
#include "particlesystem.h"

class Realtime : public QOpenGLWidget
{
public:
    Realtime(QWidget *parent = nullptr);
    void finish();                                      // Called on program exit
    void sceneChanged();
    void settingsChanged();
    void saveViewportImage(std::string filePath);
    void setCameraPathLooping(bool loop);

public slots:
    void tick(QTimerEvent* event);                      // Called once per tick of m_timer

protected:
    void initializeGL() override;                       // Called once at the start of the program
    void paintGL() override;                            // Called whenever the OpenGL context changes or by an update() request
    void resizeGL(int width, int height) override;      // Called when window size changes

private:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void timerEvent(QTimerEvent *event) override;
    void setupShapeMesh(GLuint &vao, GLuint &vbo, const std::vector<float>&data);
    void updateShapeData();
    glm::vec3 lerp(const glm::vec3 &A, const glm::vec3 &B, float u);
    glm::vec3 evalBezier(const glm::vec3 &P0, const glm::vec3 &C1, const glm::vec3 &C2, const glm::vec3 &P3, float t);

    // Tick Related Variables
    int m_timer;                                        // Stores timer which attempts to run ~60 times per second
    QElapsedTimer m_elapsedTimer;                       // Stores timer which keeps track of actual time between frames

    // Input Related Variables
    bool m_mouseDown = false;                           // Stores state of left mouse button
    glm::vec2 m_prev_mouse_pos;                         // Stores mouse position
    std::unordered_map<Qt::Key, bool> m_keyMap;         // Stores whether keys are pressed or not

    // Device Correction Variables
    double m_devicePixelRatio;

    GLuint m_shader; // Stores id of shader program
    GLuint m_particleShader;
    ParticleSystem m_particleSystem;
    GLuint m_vbo;    // Stores id of VBO
    GLuint m_vao;    // Stores id of VAO

    //glm::mat4 m_model = glm::mat4(1);
    //glm::mat4 m_view  = glm::mat4(1);
    //glm::mat4 m_proj  = glm::mat4(1);

    glm::vec4 m_lightPos; // The world-space position of the point light

    float m_ka;
    float m_kd;
    float m_ks;
    float m_shininess;

    QPoint m_prevMousePos;
    float  m_angleX;
    float  m_angleY;
    float  m_zoom;

    int m_cubeVertexCount;
    int m_cylinderVertexCount;
    int m_coneVertexCount;
    int m_sphereVertexCount;
    GLuint m_cube_vbo;
    GLuint m_cube_vao;
    GLuint m_sphere_vbo;
    GLuint m_sphere_vao;
    GLuint m_cone_vbo;
    GLuint m_cone_vao;
    GLuint m_cylinder_vbo;
    GLuint m_cylinder_vao;
    bool m_isInitialized = false; // defense check against settingsChanged()

    RenderData m_renderData;
    Camera m_camera;

    GLint m_modelLoc;
    GLint m_viewLoc;
    GLint m_projLoc;
    GLint m_camLoc;

    GLuint m_kaLoc;
    GLuint m_ksLoc;
    GLuint m_kdLoc;

    GLuint m_cAmbientLoc;
    GLuint m_cSpecularLoc;
    GLuint m_cDiffuseLoc;
    GLuint m_shininessLoc;

    float m_totalTime = 0.0f;
    // GLint m_lightColorLoc;
    // GLint m_lightPosLoc;

    bool m_loopCameraPath = true;
    bool m_cameraPathFinished = false;

};
