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

#include "camera.h"
#include "utils/scenedata.h"
#include "utils/sceneparser.h"
#include "utils/shaderloader.h"
#include "shapes/cone.h"
#include "shapes/cube.h"
#include "shapes/cylinder.h"
#include "shapes/sphere.h"
#include "settings.h"
#include "depth.h"
#include "creprays.h"
#include "particlesystem.h"
#include "postprocess.h"

struct VV {
    float cube_size;
    float cone_size;
    float cyl_size;
    float sphere_size;
    float obj_size;
};

class Realtime : public QOpenGLWidget
{
public:
    Realtime(QWidget *parent = nullptr);
    void finish();                                      // Called on program exit
    void sceneChanged();
    void settingsChanged();
    void saveViewportImage(std::string filePath);

    void render_scene(std::string filePath);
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

    // Tick Related Variables
    int m_timer;                                        // Stores timer which attempts to run ~60 times per second
    QElapsedTimer m_elapsedTimer;                       // Stores timer which keeps track of actual time between frames

    // Input Related Variables
    bool m_mouseDown = false;                           // Stores state of left mouse button
    glm::vec2 m_prev_mouse_pos;                         // Stores mouse position
    std::unordered_map<Qt::Key, bool> m_keyMap;         // Stores whether keys are pressed or not

    // Device Correction Variables
    double m_devicePixelRatio;

    // primitive stuff
    GLuint m_shader;
    GLuint vbo_cube = 0;
    GLuint vao_cube = 0;
    GLuint vbo_cone = 0;
    GLuint vao_cone = 0;
    GLuint vbo_cyl = 0;
    GLuint vao_cyl = 0;
    GLuint vbo_sphere = 0;
    GLuint vao_sphere = 0;

    GLuint vao_obj = 0;
    GLuint vbo_obj = 0;
    void obj_prep();
    void obj_shape_data_make(std::vector<GLfloat>& shape_info, std::vector<glm::vec3>& vertices, std::vector<glm::vec2>& uv_coors, glm::vec3 normal, int vert_indx, int uv_indx, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, float shininess, bool texture);
    void obj_vbo_vao(std::vector<GLfloat> shape_info, GLuint& m_vbo, GLuint& m_vao);

    // glm::mat4 m_model = glm::mat4(1);
    std::vector<GLfloat> shape_info;

    RenderData metaData;
    Camera m_camera;

    // helper functions (for sending uniform -> shader)
    void uniform_mat(std::string name, glm::mat4 actual_matrix, GLuint shader);
    void uniform_vec(std::string name, glm::vec4 actual_vec, GLuint shader);
    void uniform_float(std::string name, float actual_float, GLuint shader);
    void uniform_vec4(std::string name, std::vector<glm::vec4> actual_vec, GLuint shader);
    void uniform_vecf(std::string name, std::vector<float> actual_vec, GLuint shader);

    VV vv_info; // random ahh struct
    void vbo_vao(std::vector<GLfloat> shape_info, GLuint& m_vbo, GLuint& m_vao);
    void tesselation();
    glm::mat4 rodrigues(float theta, glm::vec3 axis);
    void delete_v(GLuint& vbo, GLuint& vao);
    void drawShapes(GLuint shader);
    void drawDepthShapes(glm::mat4 lightmatrix, GLuint shader);

    int m_p1;
    int m_p2;

    bool m_metaData_loaded = false;

    // DEPTH STUFF
    GLuint m_depthFBO;
    GLuint m_render_depth_shader;
    GLuint m_depth_shader;

    std::vector<GLuint> light_depth_maps;
    std::vector<glm::mat4> light_matrices;
    float m_depthmap_width = 512; // bigger = less aliasing
    float m_depthmap_height = 512;
    GLint shadow_slot[8] = {0, 1, 2, 3, 4, 5, 6, 7};

    GLuint m_fullscreen_vbo; // for rendering depth
    GLuint m_fullscreen_vao;

    // OCCLUSION MASK STUFF
    GLuint m_occlusionFBO;
    GLuint m_occlusion_texture;
    GLuint m_occlusion_shader;
    GLuint m_occlusion_renderbuffer;
    float m_occlusion_width;
    float m_occlusion_height;

    // CREP STUFF
    GLuint m_crep_shader;
    size_t m_crep_indx; // FOR CREP RAYS, add in json file if it's true
    glm::vec4 m_crep_pos;

    // SCENE STUFF
    GLuint m_sceneFBO;
    GLuint m_scene_texture;
    GLuint m_scene_renderbuffer;


    // ADJUSTABLE PARAMETERS (for certain tests or smoother crep rays)
    bool do_depth_test = false;
    bool do_crep_rays = false;

    float m_exposure = 0.3f; // CREP RAYS VALUES -> decide for how smooth crep rays look
    float m_decay = 0.95f;
    float m_density = .8f;
    float m_weight = 0.1f;
    int m_sample_num = 100;

    // PARTICLE STUFF
    GLuint m_particleShader;
    ParticleSystem m_particleSystem;
    int m_sphereVertexCount = 0;
    float m_totalTime = 0.0;

    // CAMERA PATH STUFF
    glm::vec3 lerp(const glm::vec3 &A, const glm::vec3 &B, float u);
    glm::vec3 evalBezier(const glm::vec3 &P0, const glm::vec3 &C1, const glm::vec3 &C2, const glm::vec3 &P3, float t);
    bool m_loopCameraPath = true;
    bool m_cameraPathFinished = false;

    // HDR & BLOOM STUFF
    PostProcess m_post; // offscreen float framebuffer + bloom + tone mapping
    // adjustable parameters for hdr & bloom
    bool do_bloom = true;
    int m_toneMapMode = 2;          // 0 = off (clamp, like project 5), 1 = Reinhard, 2 = exposure
    float m_toneExposure = 1.0f;    // only used by mode 2 (m_exposure is the crep rays' value)
    float m_lightIntensity = 1.5f;  // multiplies every light's color so lights can go above 1
    float m_bloomThreshold = 1.0f;  // how bright a pixel has to be to glow (~1.5 with crep on)
    int m_blurAmount = 10;          // blur passes, keep even (half horizontal, half vertical)
};