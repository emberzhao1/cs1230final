#include <stdexcept>
#include "raytracer/src/camera/camera.h"
#include "raytracer/src/raytracer/raytracescene.h"

using namespace raytracer;

Camera::Camera(SceneCameraData cam_data) {
//     ...

    glm::vec3 w_vec = -glm::normalize(glm::vec3(cam_data.look));
    glm::vec3 v_vec = glm::normalize(glm::vec3(cam_data.up) - (glm::dot(glm::vec3(cam_data.up), w_vec) * w_vec));
    glm::vec3 u_vec = glm::cross(v_vec, w_vec);

    glm::mat4 m_trans(
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        -cam_data.pos[0], -cam_data.pos[1], -cam_data.pos[2], 1.0f
    );

    glm::mat4 m_rot(
        u_vec[0], v_vec[0], w_vec[0], 0.0f,
        u_vec[1], v_vec[1], w_vec[1], 0.0f,
        u_vec[2], v_vec[2], w_vec[2], 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    );

    viewMatrix = m_rot * m_trans;
    invViewMatrix = glm::inverse(viewMatrix);
}

glm::mat4 Camera::getViewMatrix() const {
    // Optional TODO: implement the getter or make your own design

    return viewMatrix;
}

glm::mat4 Camera::getInverseView() const {
    return invViewMatrix;
}

float Camera::getAspectRatio(const RayTraceScene &scene) const {
    // Optional TODO: implement the getter or make your own design

    float width = scene.width();
    float height = scene.height();

    return width / height;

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