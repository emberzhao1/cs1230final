#include "realtime.h"

#include <QCoreApplication>
#include <QMouseEvent>
#include <QKeyEvent>
#include <iostream>
#include <glm/gtc/type_ptr.hpp>
#include "settings.h"

#include "shaderloader.h"
#include "utils/shapes/cone.h"
#include "utils/shapes/cylinder.h"
#include "utils/shapes/cube.h"
#include "utils/shapes/sphere.h"


// ================== Rendering the Scene!

Realtime::Realtime(QWidget *parent)
    : QOpenGLWidget(parent)
{
    m_prev_mouse_pos = glm::vec2(size().width()/2, size().height()/2);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);

    m_keyMap[Qt::Key_W]       = false;
    m_keyMap[Qt::Key_A]       = false;
    m_keyMap[Qt::Key_S]       = false;
    m_keyMap[Qt::Key_D]       = false;
    m_keyMap[Qt::Key_Control] = false;
    m_keyMap[Qt::Key_Space]   = false;

    // If you must use this function, do not edit anything above this
}

void Realtime::finish() {
    killTimer(m_timer);
    this->makeCurrent();

    // Students: anything requiring OpenGL calls when the program exits should be done here
    glDeleteBuffers(1, &m_vbo);
    glDeleteVertexArrays(1, &m_vao);
    glDeleteProgram(m_shader);
    glDeleteProgram(m_particleShader);
    m_particleSystem.cleanUp();

    this->doneCurrent();
}

void Realtime::initializeGL() {
    m_devicePixelRatio = this->devicePixelRatio();

    m_timer = startTimer(1000/60);
    m_elapsedTimer.start();

    //m_camera.setKeyframes();

    // Initializing GL.
    // GLEW (GL Extension Wrangler) provides access to OpenGL functions.
    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        std::cerr << "Error while initializing GL: " << glewGetErrorString(err) << std::endl;
    }
    std::cout << "Initialized GL: Version " << glewGetString(GLEW_VERSION) << std::endl;
    glPixelStorei(GL_PACK_ALIGNMENT,1);
    // Allows OpenGL to draw objects appropriately on top of one another
    glEnable(GL_DEPTH_TEST);
    // Tells OpenGL to only draw the front face
    glEnable(GL_CULL_FACE);
    // Tells OpenGL how big the screen is
    glViewport(0, 0, size().width() * m_devicePixelRatio, size().height() * m_devicePixelRatio);

    // Students: anything requiring OpenGL calls when the program starts should be done here
    // Set clear color to black
    glClearColor(0,0,0,1);

    // // // Enable depth testing
    // glEnable(GL_DEPTH_TEST);

    // Shader setup
    m_shader = ShaderLoader::createShaderProgram(":/resources/shaders/default.vert", ":/resources/shaders/default.frag");
    // particle shader setup
    m_particleShader = ShaderLoader::createShaderProgram(":/resources/shaders/particle.vert", ":/resources/shaders/particle.frag");
    // intialize the vertex and shader data and meshse for the scene's shapes
    updateShapeData();

    // get uniform locations for the transformation matrices and camera position
    m_modelLoc = glGetUniformLocation(m_shader, "modelMatrix");
    m_viewLoc = glGetUniformLocation(m_shader, "viewMatrix");
    m_projLoc = glGetUniformLocation(m_shader, "projMatrix");
    m_camLoc = glGetUniformLocation(m_shader, "worldCameraPosition");

    // get uniform locations for the global phong lighting coefficients
    m_kaLoc = glGetUniformLocation(m_shader, "ka");
    m_ksLoc = glGetUniformLocation(m_shader, "ks");
    m_kdLoc = glGetUniformLocation(m_shader, "kd");

    // get uniform locations for matrial properties
    m_shininessLoc = glGetUniformLocation(m_shader, "shininess");
    m_cAmbientLoc = glGetUniformLocation(m_shader, "cAmbient");
    m_cDiffuseLoc = glGetUniformLocation(m_shader, "cDiffuse");
    m_cSpecularLoc = glGetUniformLocation(m_shader, "cSpecular");

    // Initialize particle settings
    m_particleSystem.setInitialVelocity(settings.particleInitialVelocity);
    m_particleSystem.setAcceleration(settings.particleAcceleration);
    m_particleSystem.setOpacity(settings.particleOpacity / 100.0f);

    // qDebug() << "ka location: " << m_kaLoc;
    // qDebug() << "kd location: " << m_kdLoc;
    // qDebug() << "ks location: " << m_ksLoc;

    // qDebug() << "cAmbient location: " << m_cAmbientLoc;
    // qDebug() << "cDiffuse location: " << m_cDiffuseLoc;
    // qDebug() << "cSpecular location: " << m_cSpecularLoc;
    // qDebug() << "shininess location: " << m_shininessLoc;

/*    m_lightColorLoc = glGetUniformLocation(m_shader, "lightColor");
    m_lightPosLoc = glGetUniformLocation(m_shader, "lightPosition");*/

    // initialized is true
    m_isInitialized = true;
}
/**
 * @brief Realtime::setupShapeMesh helper function
 * @param vao
 * @param vbo
 * @param data
 */
void Realtime::setupShapeMesh(GLuint &vao, GLuint &vbo, const std::vector<float>&data){
    // ================== Vertex Array Objects
    // Generate VAO and store it in m_vao
    glGenVertexArrays(1, &vao);
    // Bind the VAO
    glBindVertexArray(vao);

    // generate and bind data for cube
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    // pass the cube vector into VBO
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * data.size(), data.data(), GL_STATIC_DRAW);

    // add position and color attributes to VAO
    // position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), reinterpret_cast<void*>(0));
    // color
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), reinterpret_cast<void*>(3*sizeof(GLfloat)));

    // unbind VBO and VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Realtime::paintGL() {
    // Students: anything requiring OpenGL calls every frame should be done here
    // 1. clear the screen
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // 2. bind the shader
    glUseProgram(m_shader);

    // bind the VAO
    // passing in m_view into the shader program
    glm::mat4 viewMatrix = m_camera.getViewMatrix();
    glUniformMatrix4fv(m_viewLoc, 1, GL_FALSE, &viewMatrix[0][0]);

    // passing in m_proj into the shader program
    glm::mat4 projMatrix = m_camera.getProjectionMatrix();
    glUniformMatrix4fv(m_projLoc, 1, GL_FALSE, &projMatrix[0][0]);

    // passing in world-space camera position into the sahder
    glm::vec4 position = m_camera.getViewMatrixInverse() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    glUniform4f(m_camLoc, position.x, position.y, position.z, position.w);

    // passing global ambient, specular and diffuse lighting coefficients to the fragment shader
    glUniform1f(m_kaLoc, m_renderData.globalData.ka);
    glUniform1f(m_ksLoc, m_renderData.globalData.ks);
    glUniform1f(m_kdLoc, m_renderData.globalData.kd);

    // num of light sources
    int numLights = static_cast<int>(m_renderData.lights.size());
    glUniform1i(glGetUniformLocation(m_shader, "numLights"), numLights);

    // pass the properties of each light source to the shader
    for (int i = 0; i < numLights; i++){
        const SceneLightData& light = m_renderData.lights[i];
        std::string base = "lights[" + std::to_string(i) + "].";
        glUniform1i(glGetUniformLocation(m_shader, (base + "type").c_str()), static_cast<int>(light.type));
        glUniform4fv(glGetUniformLocation(m_shader, (base + "color").c_str()), 1, glm::value_ptr(light.color));
        glUniform4fv(glGetUniformLocation(m_shader, (base + "position").c_str()), 1, glm::value_ptr(light.pos));
        glUniform4fv(glGetUniformLocation(m_shader, (base + "direction").c_str()), 1, glm::value_ptr(light.dir));
        glUniform3fv(glGetUniformLocation(m_shader, (base + "function").c_str()), 1, glm::value_ptr(light.function));
        glUniform1f(glGetUniformLocation(m_shader, (base + "angle").c_str()), light.angle);
        glUniform1f(glGetUniformLocation(m_shader, (base + "penumbra").c_str()), light.penumbra);
    }
    // iterate through all shapes in the scene and render each one
    for (const RenderShapeData& shape : m_renderData.shapes) {
        glUniformMatrix4fv(m_modelLoc, 1, GL_FALSE, &shape.ctm[0][0]);
        glUniform4fv(m_cAmbientLoc, 1, glm::value_ptr(shape.primitive.material.cAmbient));
        glUniform4fv(m_cDiffuseLoc, 1, glm::value_ptr(shape.primitive.material.cDiffuse));
        glUniform4fv(m_cSpecularLoc, 1, glm::value_ptr(shape.primitive.material.cSpecular));
        glUniform1f(m_shininessLoc, shape.primitive.material.shininess);
        // bind VAO and draw shape
        switch(shape.primitive.type){
        case PrimitiveType::PRIMITIVE_CUBE:
            glBindVertexArray(m_cube_vao);
            glDrawArrays(GL_TRIANGLES, 0, m_cubeVertexCount);
            break;
        case PrimitiveType::PRIMITIVE_CONE:
            glBindVertexArray(m_cone_vao);
            glDrawArrays(GL_TRIANGLES, 0, m_coneVertexCount);
            break;
        case PrimitiveType::PRIMITIVE_CYLINDER:
            glBindVertexArray(m_cylinder_vao);
            glDrawArrays(GL_TRIANGLES, 0, m_cylinderVertexCount);
            break;
        case PrimitiveType::PRIMITIVE_SPHERE:
            glBindVertexArray(m_sphere_vao);
            glDrawArrays(GL_TRIANGLES, 0, m_sphereVertexCount);
            break;
        }
    }
    // unbind the VAO
    glBindVertexArray(0);
    // unbind the shader
    glUseProgram(0);

    m_particleSystem.renderParticles(m_particleShader, m_sphere_vao, m_camera.getViewMatrix(), m_camera.getProjectionMatrix(), m_sphereVertexCount);
}

void Realtime::resizeGL(int w, int h) {
    // Tells OpenGL how big the screen is
    glViewport(0, 0, size().width() * m_devicePixelRatio, size().height() * m_devicePixelRatio);

    // Students: anything requiring OpenGL calls when the program starts should be done here

    // set aspect ratio
    float aspectRatio = static_cast<float>(w) / static_cast<float>(h);
    m_camera.setAspectRatio(aspectRatio);
    m_camera.updatePixelDimensions(w, h, settings.nearPlane, settings.farPlane);
}

void Realtime::sceneChanged() {
    // avoid data accumulation
    m_renderData.lights.clear();
    m_renderData.shapes.clear();
    m_totalTime = 0.0f;

    bool success = SceneParser::parse(settings.sceneFilePath, m_renderData);

    // qDebug() << "Parse Success:" << success;
    // qDebug() << "Number of Shapes:" << m_renderData.shapes.size();
    // qDebug() << "Camera Pos:" << m_renderData.cameraData.pos.x
    //                           << m_renderData.cameraData.pos.y
    //                           << m_renderData.cameraData.pos.z;

    if (success){
        m_camera.setViewMatrix(m_renderData.cameraData.look, m_renderData.cameraData.up, m_renderData.cameraData.pos);
        m_camera.setHeightAngle(m_renderData.cameraData.heightAngle);
        m_camera.updatePixelDimensions(size().width(), size().height(), settings.nearPlane, settings.farPlane);
        m_camera.setKeyframes(m_renderData.cameraKeyframes);
        update(); // asks for a PaintGL() call to occur
    }
}

void Realtime::settingsChanged() {
    // has everything been initialized by initializeGL()?
    if (!m_isInitialized){
        return;
    }
    // bind openGl context for UI triggers
    makeCurrent();
    float theta_h = m_renderData.cameraData.heightAngle;
    float theta_w = m_camera.getAspectRatio() * theta_h;
    m_camera.setProjectionMatrix(theta_w, theta_h, settings.nearPlane, settings.farPlane);
    m_particleSystem.setInitialVelocity(
        settings.particleInitialVelocity
        );

    m_particleSystem.setAcceleration(
        settings.particleAcceleration
        );

    m_particleSystem.setOpacity(
        settings.particleOpacity / 100.0f
        );
    updateShapeData();
    update(); // asks for a PaintGL() call to occur
}

void Realtime::updateShapeData(){
    // Cube
    Cube cube;
    cube.updateParams(settings.shapeParameter1);
    std::vector<float> cubeData = cube.generateShape();
    m_cubeVertexCount = cubeData.size() / 6; // always / 6 because each vertex is stored with 6 floats (x,y,z) position and normal
    setupShapeMesh(m_cube_vao, m_cube_vbo, cubeData);

    // cone
    Cone cone;
    cone.updateParams(settings.shapeParameter1, settings.shapeParameter2);
    std::vector<float> coneData = cone.generateShape();
    m_coneVertexCount = coneData.size() / 6;
    setupShapeMesh(m_cone_vao, m_cone_vbo, coneData);

    // cylinder
    Cylinder cylinder;
    cylinder.updateParams(settings.shapeParameter1, settings.shapeParameter2);
    std::vector<float> cylinderData = cylinder.generateShape();
    m_cylinderVertexCount = cylinderData.size() / 6;
    setupShapeMesh(m_cylinder_vao, m_cylinder_vbo, cylinderData);

    // sphere
    Sphere sphere;
    sphere.updateParams(settings.shapeParameter1, settings.shapeParameter2);
    std::vector<float> sphereData = sphere.generateShape();
    m_sphereVertexCount = sphereData.size() / 6;
    setupShapeMesh(m_sphere_vao, m_sphere_vbo, sphereData);
}
// ================== Camera Movement!

void Realtime::keyPressEvent(QKeyEvent *event) {
    m_keyMap[Qt::Key(event->key())] = true;
}

void Realtime::keyReleaseEvent(QKeyEvent *event) {
    m_keyMap[Qt::Key(event->key())] = false;
}

void Realtime::mousePressEvent(QMouseEvent *event) {
    if (event->buttons().testFlag(Qt::LeftButton)) {
        m_mouseDown = true;
        m_prev_mouse_pos = glm::vec2(event->position().x(), event->position().y());
    }
}

void Realtime::mouseReleaseEvent(QMouseEvent *event) {
    if (!event->buttons().testFlag(Qt::LeftButton)) {
        m_mouseDown = false;
    }
}

void Realtime::mouseMoveEvent(QMouseEvent *event) {
    if (m_mouseDown) {
        int posX = event->position().x();
        int posY = event->position().y();
        int deltaX = posX - m_prev_mouse_pos.x;
        int deltaY = posY - m_prev_mouse_pos.y;
        m_prev_mouse_pos = glm::vec2(posX, posY);

        // Use deltaX and deltaY here to rotate
        m_camera.rotateYaw(deltaX); // left/right
        m_camera.rotatePitch(deltaY); // up/down
        update(); // asks for a PaintGL() call to occur
    }
}
void Realtime::setCameraPathLooping(bool loop) {
    m_loopCameraPath = loop;

    // Restart the camera animation when the setting changes
    m_totalTime = 0.0f;
    m_cameraPathFinished = false;
}
void Realtime::timerEvent(QTimerEvent *event) {
    int elapsedms   = m_elapsedTimer.elapsed();
    float deltaTime = elapsedms * 0.001f;
    m_totalTime += deltaTime;
    static float dripTimer = 0.0f;
    dripTimer += deltaTime;
    if (dripTimer >= 2.5f){ // spawn every 2.5 seconds;
        int numParticles = 1 + (rand() % 2); // spawn up to 3 droplets
        for (int i = 0; i < numParticles; i++){
            m_particleSystem.spawnParticle();
        }
        dripTimer = 0.0f;
    }
    m_particleSystem.updateParticles(deltaTime);
    m_elapsedTimer.restart();

    // camera movement occurs at 5 world-space units per second
    float distance = 5.0f * deltaTime;
    const auto& keyframes = m_camera.getKeyframes();

    if (keyframes.size() >= 2  && !m_cameraPathFinished)  {
        float startTime = keyframes.front().time;
        float endTime = keyframes.back().time;
        float duration = endTime - startTime;
        // track time in path
        float animTime;

        if (m_loopCameraPath) {
            // Loop continuously
            animTime = startTime + std::fmod(m_totalTime, duration);
        } else {
            // Play once, then clamp to the final keyframe
            animTime = std::min(startTime + m_totalTime, endTime);
        }
        if (!m_loopCameraPath && m_totalTime >= duration) {
            m_cameraPathFinished = true;
        }
        glm::vec3 currentPos;
        glm::vec3 currentLook;

        if (m_cameraPathFinished) {
            // Keep the camera at the final keyframe
            currentPos = keyframes.back().position;
            currentLook = keyframes.back().lookAt;
        } else {
            // find which keyframe segment animTime falls into
            int segment = 0;
            for (int i = 0; i < keyframes.size() - 1; i++){
                if (animTime >= keyframes[i].time && animTime <= keyframes[i + 1].time){
                    segment = static_cast<int>(i);
                    break;
                }
            }

            // normalize t within the segment's duration
            float segStart = keyframes[segment].time;
            float segEnd = keyframes[segment + 1].time;
            float t = (animTime - segStart) / (segEnd - segStart);
            // interpolate between bezier curves
            // identify surrounding keyframes with boundary clamping
            int prevIdx = std::max(0, segment - 1);
            int nextIdx = std::min(static_cast<int>(keyframes.size() - 1), segment + 2);

            const auto &K0 = keyframes[segment];
            const auto &K1 = keyframes[segment + 1];
            const auto &K_prev = keyframes[prevIdx];
            const auto &K_next = keyframes[nextIdx];

            // compute buckley's time ratio
            float dt_left = (segment > 0) ? (K0.time - K_prev.time) : (K1.time - K0.time);
            float dt_right = K1.time - K0.time;
            float PR_i = dt_right / dt_left;

            // calculate C1_i for Position and LookAt with lerp
            glm::vec3 R_pos = lerp(K_prev.position, K0.position, 1.0f + PR_i);
            glm::vec3 T_pos = lerp(R_pos, K1.position, 0.5f);
            glm::vec3 posC1 = lerp(K0.position, T_pos, 1.0f / 3.0f);

            glm::vec3 R_look = lerp(K_prev.lookAt, K0.lookAt, 1.0f + PR_i);
            glm::vec3 T_look = lerp(R_look, K1.lookAt, 0.5f);
            glm::vec3 lookC1 = lerp(K0.lookAt, T_look,  1.0f / 3.0f);

            // calculate C2_i using C1 of the next segment
            float dt_next = (segment + 2 < keyframes.size()) ? (K_next.time - K1.time) : dt_right;
            float PR_next = dt_next / dt_right;

            glm::vec3 R_next_pos = lerp(K0.position, K1.position, 1.0f + PR_next);
            glm::vec3 T_next_pos = lerp(R_next_pos, K_next.position, 0.5f);
            glm::vec3 posC1_next = lerp(K1.position, T_next_pos, 1.0f / 3.0f);
            glm::vec3 posC2 = lerp(K1.position, posC1_next, -1.0f / PR_next);

            glm::vec3 R_next_look = lerp(K0.lookAt, K1.lookAt, 1.0f + PR_next);
            glm::vec3 T_next_look = lerp(R_next_look, K_next.lookAt, 0.5f);
            glm::vec3 lookC1_next = lerp(K1.lookAt, T_next_look, 1.0f / 3.0f);
            glm::vec3 lookC2 = lerp(K1.lookAt, lookC1_next, -1.0f / PR_next);

            // eval smooth position & lookAt curves
            currentPos = evalBezier(K0.position, posC1, posC2, K1.position, t);
            currentLook = evalBezier(K0.lookAt, lookC1, lookC2, K1.lookAt, t);

            // OLD linear interpolation position and look method
            // currentPos = (1.0f - t) * keyframes[segment].position +  t * keyframes[segment + 1].position;
            // currentLook = (1.0f - t) * keyframes[segment].lookAt + t * keyframes[segment + 1].lookAt;
            }
            // look direction vector
            glm::vec3 lookDir = currentLook - currentPos;
            m_camera.setCameraView(currentPos, lookDir);
        }

    // camera path
    // Use deltaTime and m_keyMap here to move around
    if (m_keyMap[Qt::Key_W]){
        m_camera.translateCamera("W", distance);
    } if (m_keyMap[Qt::Key_S]){
        m_camera.translateCamera("S", distance);
    } if (m_keyMap[Qt::Key_A]){
        m_camera.translateCamera("A", distance);
    } if (m_keyMap[Qt::Key_D]){
        m_camera.translateCamera("D", distance);
    } if (m_keyMap[Qt::Key_Space]){
        m_camera.translateCamera("space", distance);
    } if (m_keyMap[Qt::Key_Control]){
        m_camera.translateCamera("ctrl", distance);
    }
    update(); // asks for a PaintGL() call to occur
}
// linear interpolation calculation: (1 - u) * A + u * B
glm::vec3 Realtime::lerp(const glm::vec3 &A, const glm::vec3 &B, float u){
    return (1.0f - u) * A + u * B;
}
glm::vec3 Realtime::evalBezier(const glm::vec3 &P0, const glm::vec3 &C1, const glm::vec3 &C2, const glm::vec3 &P3, float t){
    float u = 1.0f - t;
    return u*u*u * P0 + 3.0f * u * u * t * C1 + 3.0f * u * t * t * C2 + t*t*t * P3;
}


// DO NOT EDIT
void Realtime::saveViewportImage(std::string filePath) {
    // Make sure we have the right context and everything has been drawn
    makeCurrent();

    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    int fixedWidth = viewport[2];
    int fixedHeight = viewport[3];

    // Create Frame Buffer
    GLuint fbo;
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    // Create a color attachment texture
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, fixedWidth, fixedHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);

    // Optional: Create a depth buffer if your rendering uses depth testing
    GLuint rbo;
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, fixedWidth, fixedHeight);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbo);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr << "Error: Framebuffer is not complete!" << std::endl;
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        return;
    }

    // Render to the FBO
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glViewport(0, 0, fixedWidth, fixedHeight);

    // Clear and render your scene here
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    paintGL();

    // Read pixels from framebuffer
    std::vector<unsigned char> pixels(fixedWidth * fixedHeight * 3);
    glReadPixels(0, 0, fixedWidth, fixedHeight, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

    // Unbind the framebuffer to return to default rendering to the screen
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Convert to QImage
    QImage image(pixels.data(), fixedWidth, fixedHeight, fixedWidth * 3, QImage::Format_RGB888);
    QImage flippedImage = image.mirrored(); // Flip the image vertically

    // Save to file using Qt
    QString qFilePath = QString::fromStdString(filePath);
    if (!flippedImage.save(qFilePath)) {
        std::cerr << "Failed to save image to " << filePath << std::endl;
    }

    // Clean up
    glDeleteTextures(1, &texture);
    glDeleteRenderbuffers(1, &rbo);
    glDeleteFramebuffers(1, &fbo);
}
