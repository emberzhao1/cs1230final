#include <stdexcept>
#include "camera.h"
#include "../utils/scenedata.h"

Camera::Camera(float width, float height, const SceneCameraData& cameraData):
    m_heightAngle(cameraData.heightAngle),
    m_aspectRatio(width / height), m_look(cameraData.look), m_up(cameraData.up), m_pos(cameraData.pos) {
    setViewMatrix(cameraData.look, cameraData.up, cameraData.pos);
}

void Camera::setKeyframes(const std::vector<SceneCameraKeyframe>& keyframes) {
    m_keyframes.clear();

    for (const SceneCameraKeyframe& keyframe : keyframes) {
        m_keyframes.push_back({
            keyframe.position,
            keyframe.lookAt,
            keyframe.time
        });
    }
}

// void Camera::setKeyframes(){
//     glm::vec3 lookAt(0.0f, 0.0f, -6.5f);
//     glm::vec3 lookAt2(6.5f, 0.0f, -6.5f);
//     glm::vec3 lookAt3(0.0f, 6.5f, -6.5f);

//     m_keyframes = {
//         // front
//         {glm::vec3( 15.0f, 4.0f,  -6.5f), lookAt, 0.0f},

//         // right
//         {glm::vec3( 0.0f, 4.0f,  5.5f),  lookAt, 4.0f},

//         // back
//         {glm::vec3(-15.0f, 4.0f,  -6.5f), lookAt, 8.0f},

//         // left
//         {glm::vec3( 0.0f, 4.0f,  -18.5f), lookAt, 12.0f},

//         // return to front
//         {glm::vec3( 15.0f, 4.0f,  -6.5f), lookAt, 16.0f}
//     };
// }
/**
 * @brief Camera::getViewMatrix
 * @return m_viewMatrix
 */
glm::mat4 Camera::getViewMatrix() const {
    return m_viewMatrix;
}
/**
 * @brief Camera::getViewMatrixInverse
 * @return m_viewMatrixInverse
 */
glm::mat4 Camera::getViewMatrixInverse() const {
    return m_viewMatrixInverse;
}
std::vector<Camera::Keyframe> Camera::getKeyframes(){
    return m_keyframes;
}
/**
 * @brief Camera::setViewMatrix calculates (u,v,w), the view matrix, and the inverse view matrix
 * @param cameraData
 */
void Camera::setViewMatrix(glm::vec4 look, glm::vec4 up, glm::vec4 pos){
    // pos - where is the camera located with respect to the origin in the world coordinate system?
    // look - the direction the camera is pointing
    //  up - the rotation of the camera about look
    m_look = look;
    m_pos = pos;
    m_up = up;
    // 1. find w,v,u coordinates
    // w = -look
    m_w = glm::normalize(-look);

    // v = perpendicular to look in plane defined by look & up
    glm::vec4 v = up - glm::dot(up, m_w)*m_w;
    m_v = glm::normalize(v);

    // u - perpendicular to v & w
    glm::vec3 u = glm::cross(glm::vec3(m_v), glm::vec3(m_w));
    m_u = glm::vec4(u, 0.0f);

    // 2. transform into camera space
    // translation matrix to translate to the origin
    glm::mat4 translate;
    translate[0] = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
    translate[1] = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
    translate[2] = glm::vec4(0.0f, 0.0f, 1.0f, 0.0f);
    translate[3] = glm::vec4(-pos.x, -pos.y, -pos.z, 1.0f);

    // rotation matrix to align u, v, w with x, y, z
    glm::mat4 rotate;
    rotate[0] = glm::vec4(m_u.x, m_v.x, m_w.x, 0.0f);
    rotate[1] = glm::vec4(m_u.y, m_v.y, m_w.y, 0.0f);
    rotate[2] = glm::vec4(m_u.z, m_v.z, m_w.z, 0.0f);
    rotate[3] = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

    m_viewMatrix = rotate * translate;
    m_viewMatrixInverse = glm::inverse(m_viewMatrix);
}
glm::vec4 Camera::getU() const{
    return m_u;
}
glm::vec4 Camera::getV() const{
    return m_v;
}
/**
 * @brief Camera::getAspectRatio - ratio of width to height of viewing window
 * @return m_aspectRatio
 */
float Camera::getAspectRatio() const {
    return m_aspectRatio;
}

void Camera::setAspectRatio(float ratio) {
    m_aspectRatio = ratio;
}

/**
 * @brief Camera::getHeightAngle
 * @return m_heightAngle
 */
float Camera::getHeightAngle() const {
    return m_heightAngle;
}

void Camera::updatePixelDimensions(int width, int height, float nearPlane, float farPlane) {
    // divison by zero check
    if (height <= 0 || width <= 0){
        return;
    }

    m_aspectRatio = static_cast<float>(width) / static_cast<float>(height);
    // field of view y
    float fovY = std::tan(m_heightAngle / 2.0f);
    // dx = U/W
    m_dx = 2.0f * m_aspectRatio * fovY/ static_cast<float>(width);

    // dy = V/H
    m_dy = 2.0f * fovY / static_cast<float>(height);
    // ensure fov is in radians
    float theta_h = (m_heightAngle > 3.15f) ? glm::radians(m_heightAngle) : m_heightAngle;
    float theta_w = 2.0f * std::atan(m_aspectRatio * std::tan(theta_h/2.0f));
    // update camera projection matrix
    setProjectionMatrix(theta_w, theta_h, nearPlane, farPlane);
}

float Camera::getDx(int width) const{
    // field of view y
    float fovY = std::tan(m_heightAngle / 2.0f);
    // dx = U/W
    //m_dx = 2.0f * m_aspectRatio * fovY/ width;
    return 2.0f * m_aspectRatio * fovY/ width;
}

float Camera::getDy(int height) const{
    // field of view y
    float fovY = std::tan(m_heightAngle / 2.0f);
    return 2.0f * fovY / height;
}
float Camera::getFocalLength() const {
    // Optional TODO: implement the getter or make your own design
    throw std::runtime_error("not implemented");
}

float Camera::getAperture() const {
    // Optional TODO: implement the getter or make your own design
    throw std::runtime_error("not implemented");
}

void Camera::setProjectionMatrix(float theta_w, float theta_h, float near, float far) {
    // c = unhinging ratio
    float c = -near/far;
    glm::mat4 scale;
    scale[0] = glm::vec4(1/(far * tan(theta_w/2)), 0.0f, 0.0f, 0.0f);
    scale[1] = glm::vec4(0.0f, 1/(far * tan(theta_h/2)), 0.0f, 0.0f);
    scale[2] = glm::vec4(0.0f, 0.0f, 1/far, 0.0f);
    scale[3] = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

    // 'unhinging' transformation matrix to map perspective to parallel
    glm::mat4 mpp;
    mpp[0] = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
    mpp[1] = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
    mpp[2] = glm::vec4(0.0f, 0.0f, 1/(1 +c), -1.0f);
    mpp[3] = glm::vec4(0.0f, 0.0f, -c/(1 + c), 0.0f);

    // remapping z for openGL matrix
    glm::mat4 remap_z(1.0f);
    remap_z[2] = glm::vec4(0.0f, 0.0f, -2.0f, 0.0f);
    remap_z[3] = glm::vec4(0.0f, 0.0f, -1.0f, 1.0f);

    // perspective matrix
    glm::mat4 perspective = remap_z * mpp * scale;

    // OpenGL homogenizes for us
    m_projectionMatrix = perspective;
}

glm::mat4 Camera::getProjectionMatrix(){
    return m_projectionMatrix;
}

void Camera::setHeightAngle(float angle){
    m_heightAngle = angle;
}
/**
 * @brief Camera::translateCamera
 * @param key
 * @param distance
 */
void Camera::translateCamera(std::string key, float distance){
    glm::vec3 lookDir = glm::normalize(glm::vec3(m_look));
    glm::vec3 upDir = glm::normalize(glm::vec3(m_up));

    glm::vec3 rightDir = glm::normalize(glm::cross(lookDir, upDir));
    glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);

    if (key == "W"){ // look
        m_pos += glm::vec4(lookDir * distance, 0.0f);
    } if (key == "S"){ // -look
        m_pos -= glm::vec4(lookDir * distance, 0.0f);
    } if (key == "A"){ // left
        m_pos -= glm::vec4(rightDir * distance, 0.0f);
    } if (key == "D"){ // right
        m_pos += glm::vec4(rightDir * distance, 0.0f);
    } if (key == "space"){ // world space vector (0,1,0)
        m_pos += glm::vec4(worldUp * distance, 0.0f);
    } if (key == "ctrl"){ // world space vector (0,-1,0)
        m_pos -= glm::vec4(worldUp * distance, 0.0f);
    }

    setViewMatrix(m_look, m_up, m_pos);
}

void Camera::setCameraView(const glm::vec3& newPos, const glm::vec3& newLook){
    m_pos = glm::vec4(newPos, 1.0f);
    m_look = glm::vec4(glm::normalize(newLook), 0.0f);
    setViewMatrix(m_look, m_up, m_pos);
}
/**
 * @brief Camera::rotateYaw
 * @param deltaX
 */
void Camera::rotateYaw(float deltaX){
    // sensitivity scale factor
    float angle = deltaX * 0.005f;
    glm::vec3 worldY = glm::vec3(0.0f, 1.0f, 0.0f);

    // rotate look and up around world Y (0,1,0)
    glm::vec3 look3 = rotateVector(glm::vec3(m_look), worldY, angle);
    glm::vec3 up3 = rotateVector(glm::vec3(m_up), worldY, angle);

    setViewMatrix(glm::vec4(look3, 0.0f), glm::vec4(up3, 0.0f), m_pos);
}
/**
 * @brief Camera::rotatePitch
 * @param deltaY
 */
void Camera::rotatePitch(float deltaY){
    float angle = deltaY * 0.005f;

    // camera right axis u = cross(look,up)
    glm::vec3 rightDir = glm::cross(glm::vec3(m_look), glm::vec3(m_up));

    // rotate look and up around the camera right axis
    glm::vec3 look3 = rotateVector(glm::vec3(m_look), rightDir, angle);
    glm::vec3 up3 = rotateVector(glm::vec3(m_up), rightDir, angle);

    setViewMatrix(glm::vec4(look3, 0.0f), glm::vec4(up3, 0.0f), m_pos);

}
/**
 * @brief Camera::rotateVector
 * @param v
 * @param axis
 * @param angle
 * @return
 */
glm::vec3 Camera::rotateVector(const glm::vec3 &v, const glm::vec3 &axis, float angle){
    glm::vec3 u = glm::normalize(axis);
    float cosAngle = std::cos(angle);
    float sinAngle = std::sin(angle);
    // rodrigues formula to rotate vector v around axis u
    return v * cosAngle + glm::cross(u,v) * sinAngle + u * glm::dot(u,v) * (1.0f - cosAngle);
}
