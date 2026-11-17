#include "realtime.h"

#include <QCoreApplication>
#include <QMouseEvent>
#include <QKeyEvent>
#include <iostream>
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

    this->doneCurrent();
}

void Realtime::initializeGL() {
    m_devicePixelRatio = this->devicePixelRatio();

    m_timer = startTimer(1000/60);
    m_elapsedTimer.start();

    // Initializing GL.
    // GLEW (GL Extension Wrangler) provides access to OpenGL functions.
    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        std::cerr << "Error while initializing GL: " << glewGetErrorString(err) << std::endl;
    }
    std::cout << "Initialized GL: Version " << glewGetString(GLEW_VERSION) << std::endl;

    // Allows OpenGL to draw objects appropriately on top of one another
    glEnable(GL_DEPTH_TEST);
    // Tells OpenGL to only draw the front face
    glEnable(GL_CULL_FACE);
    // Tells OpenGL how big the screen is
    glViewport(0, 0, size().width() * m_devicePixelRatio, size().height() * m_devicePixelRatio);

    // Students: anything requiring OpenGL calls when the program starts should be done here
    // Set clear color to black
    glClearColor(0.2,0.3,0.4,1);

    // // Enable depth testing
    glEnable(GL_DEPTH_TEST);

    // Shader setup
    m_shader = ShaderLoader::createShaderProgram(":/resources/shaders/default.vert", ":/resources/shaders/default.frag");

    updateShapeData();

    // passing in m_ka into the fragment shader
    GLint m_kaLoc = glGetUniformLocation(m_shader, "k_a");

    // passing in m_ks into the shader
    GLint m_ksLoc = glGetUniformLocation(m_shader, "k_s");

    // passing in shininess into the shader
    GLint m_shiniessLoc = glGetUniformLocation(m_shader, "shininess");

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
    GLint viewLocation = glGetUniformLocation(m_shader, "viewMatrix");
    glm::mat4 viewMatrix = m_camera.getViewMatrix();
    glUniformMatrix4fv(viewLocation, 1, GL_FALSE, &viewMatrix[0][0]);

    GLint projLocation = glGetUniformLocation(m_shader, "projMatrix");
    glm::mat4 projMatrix = m_camera.getProjectionMatrix();
    // passing in m_proj into the shader program
    glUniformMatrix4fv(projLocation, 1, GL_FALSE, &projMatrix[0][0]);

    // qDebug() << "view matrix";
    // for (int i = 0; i < 4; i++){
    //     qDebug() << viewMatrix[0][i] << viewMatrix[1][i] << viewMatrix[2][i] << viewMatrix[3][i];
    // }

    // qDebug() << "proj matrix";
    // for (int i = 0; i < 4; i++){
    //     qDebug() << projMatrix[0][i] << projMatrix[1][i] << projMatrix[2][i] << projMatrix[3][i];
    // }

    // passing in m_model as a uniform into the shader program
    GLint modelLocation = glGetUniformLocation(m_shader, "modelMatrix");

    // passing in world-space camera position into the sahder
    GLint worldCamLocation = glGetUniformLocation(m_shader, "worldCameraPosition");
    glm::vec4 position = m_camera.getViewMatrixInverse() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    glUniform4f(worldCamLocation, position.x, position.y, position.z, position.w);

    for (const RenderShapeData& shape : m_renderData.shapes) {
        glUniformMatrix4fv(modelLocation, 1, GL_FALSE, &shape.ctm[0][0]);
        // glUniform4fv(m_kaLoc, m_ka);
        // glUniform1f(m_ksLoc, m_ks);
        // glUniform1f(m_shininessLoc, m_shininess);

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

    //glUniformMatrix4fv(modelLocation, 1, GL_FALSE, &m_model[0][0]);


    // draw the VAO
    //glDrawArrays(GL_TRIANGLES, 0, 3);
    // unbind the VAO
    glBindVertexArray(0);
    // unbind the shader
    glUseProgram(0);
}

void Realtime::resizeGL(int w, int h) {
    // Tells OpenGL how big the screen is
    glViewport(0, 0, size().width() * m_devicePixelRatio, size().height() * m_devicePixelRatio);

    // Students: anything requiring OpenGL calls when the program starts should be done here

    // set aspect ratio
    float aspectRatio = static_cast<float>(w) / static_cast<float>(h);
    m_camera.setAspectRatio(aspectRatio);

    // fov angles
    float theta_h = m_renderData.cameraData.heightAngle;
    float theta_w = aspectRatio * theta_h;

    // update projection matrix
    m_camera.setProjectionMatrix(theta_w, theta_h, settings.nearPlane, settings.farPlane);
}

void Realtime::sceneChanged() {

    bool success = SceneParser::parse(settings.sceneFilePath, m_renderData);

    // qDebug() << "Parse Success:" << success;
    // qDebug() << "Number of Shapes:" << m_renderData.shapes.size();
    // qDebug() << "Camera Pos:" << m_renderData.cameraData.pos.x
    //                           << m_renderData.cameraData.pos.y
    //                           << m_renderData.cameraData.pos.z;

    if (success){
        m_camera.setViewMatrix(m_renderData.cameraData.look, m_renderData.cameraData.up, m_renderData.cameraData.pos);
        m_camera.setHeightAngle(m_renderData.cameraData.heightAngle);
        m_camera.updatePixelDimensions(size().width(), size().height());
        float theta_h = m_renderData.cameraData.heightAngle;
        float theta_w = m_camera.getAspectRatio() * theta_h;
        m_camera.setProjectionMatrix(theta_w, theta_h,settings.nearPlane, settings.farPlane);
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
    updateShapeData();
    update(); // asks for a PaintGL() call to occur
}

void Realtime::updateShapeData(){
    // Cube
    Cube cube;
    cube.updateParams(settings.shapeParameter1);
    std::vector<float> cubeData = cube.generateShape();
    m_cubeVertexCount = cubeData.size() / 6;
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

        update(); // asks for a PaintGL() call to occur
    }
}

void Realtime::timerEvent(QTimerEvent *event) {
    int elapsedms   = m_elapsedTimer.elapsed();
    float deltaTime = elapsedms * 0.001f;
    m_elapsedTimer.restart();

    // Use deltaTime and m_keyMap here to move around

    update(); // asks for a PaintGL() call to occur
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
    QImage image(pixels.data(), fixedWidth, fixedHeight, QImage::Format_RGB888);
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
