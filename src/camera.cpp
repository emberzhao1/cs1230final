#include <stdexcept>
#include "camera.h"

// Camera::Camera() {
// //     ...
// }

glm::mat4 Camera::calcViewMatrix(glm::vec4 look, glm::vec4 up, glm::vec4 pos) {
    glm::vec3 w_vec = -glm::normalize(glm::vec3(look));
    glm::vec3 v_vec = glm::normalize(glm::vec3(up) - (glm::dot(glm::vec3(up), w_vec) * w_vec));
    glm::vec3 u_vec = glm::cross(v_vec, w_vec);

    glm::mat4 m_trans(
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        -pos[0], -pos[1], -pos[2], 1.0f
    );

    glm::mat4 m_rot(
        u_vec[0], v_vec[0], w_vec[0], 0.0f,
        u_vec[1], v_vec[1], w_vec[1], 0.0f,
        u_vec[2], v_vec[2], w_vec[2], 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    );

    return m_rot * m_trans;
}

void Camera::setMatrix(SceneCameraData cam_data) {
    // glm::vec3 w_vec = -glm::normalize(glm::vec3(cam_data.look));
    // glm::vec3 v_vec = glm::normalize(glm::vec3(cam_data.up) - (glm::dot(glm::vec3(cam_data.up), w_vec) * w_vec));
    // glm::vec3 u_vec = glm::cross(v_vec, w_vec);

    // glm::mat4 m_trans(
    //     1.0f, 0.0f, 0.0f, 0.0f,
    //     0.0f, 1.0f, 0.0f, 0.0f,
    //     0.0f, 0.0f, 1.0f, 0.0f,
    //     -cam_data.pos[0], -cam_data.pos[1], -cam_data.pos[2], 1.0f
    // );

    // glm::mat4 m_rot(
    //     u_vec[0], v_vec[0], w_vec[0], 0.0f,
    //     u_vec[1], v_vec[1], w_vec[1], 0.0f,
    //     u_vec[2], v_vec[2], w_vec[2], 0.0f,
    //     0.0f, 0.0f, 0.0f, 1.0f
    // );

    // viewMatrix = m_rot * m_trans;
    viewMatrix = calcViewMatrix(cam_data.look, cam_data.up, cam_data.pos);
    invViewMatrix = glm::inverse(viewMatrix);

    // m_model = glm::mat4(1.0f);
    // m_projection = (glm::radians(45.0f), 4.0/3.0, 0.1f, 100.0f);

    glm::mat4 proja(
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, -2.0f, 0.0f,
        0.0f, 0.0f, -1.0f, 1.0f
    );
    
    float c = -((float)settings.nearPlane/settings.farPlane);
    glm::mat4 projb(
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f/(1.0f + c), -1.0f,
        0.0f, 0.0f, -c/(1.0f + c), 0.0f
    );

    float scaleY = glm::tan(cam_data.heightAngle / 2.0f);
    float scaleX = scaleY * this->aspectRatio;

    glm::mat4 projc(
        1.0f / (settings.farPlane * scaleX), 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f / (settings.farPlane * scaleY), 0.0f, 0.0f,
        0.0f, 0.0f, (1.0f / settings.farPlane), 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    );
    
    m_projection = proja * projb * projc;
    inv_projection = glm::inverse(m_projection);
    VP = m_projection * viewMatrix;
}


glm::vec4 Camera::clipToLight(glm::vec4 clip_coor, glm::mat4 lightViewMatrix) {
    glm::vec4 light_view = inv_projection * clip_coor;
    light_view /= light_view.w; // turn 4d into 3d after mlutiplying by inverse
    light_view = lightViewMatrix * invViewMatrix * light_view; // in world space -> then in light space

    return light_view;
}


glm::mat4 Camera::getViewMatrix() const {
    return viewMatrix;
}

glm::mat4 Camera::getVP() const {
    return VP;
}

glm::mat4 Camera::getInverseView() const {
    return invViewMatrix;
}

// void Camera::setVM(glm::mat4 view) {
//     viewMatrix = view;
// }

void Camera::setAspectRatio(int w, int h) {
    aspectRatio = static_cast<float>(w) / static_cast<float>(h);
    cam_height = h;
    cam_width = w;

}

float Camera::getAspectRatio() const {
    return aspectRatio;

}

float Camera::getHeightAngle(const SceneCameraData &cam_data) const {
    // Optional TODO: implement the getter or make your own design

    return cam_data.heightAngle;
}

float Camera::getFocalLength(const SceneCameraData &cam_data) const {
    // Optional TODO: implement the getter or make your own design
    
    return cam_data.focalLength;
}

float Camera::getAperture(const SceneCameraData &cam_data) const {
    // Optional TODO: implement the getter or make your own design
    
    return cam_data.aperture;
}