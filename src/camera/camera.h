#pragma once

#include <glm/glm.hpp>
#include "../utils/scenedata.h"

// A class representing a virtual camera.

// Feel free to make your own design choices for Camera class, the functions below are all optional / for your convenience.
// You can either implement and use these getters, or make your own design.
// If you decide to make your own design, feel free to delete these as TAs won't rely on them to grade your assignments.

class Camera {
public:
    struct Keyframe {
        glm::vec3 position;
        glm::vec3 lookAt;
        float time;
    };

    Camera() = default;

    Camera(float width, float height, const SceneCameraData& cameraData);
    // Returns the view matrix for the current camera settings.
    glm::mat4 getViewMatrix() const;

    // Returns the inverse of the view matrix for the current camera settings.
    glm::mat4 getViewMatrixInverse() const;

    void setViewMatrix(glm::vec4 look, glm::vec4 up, glm::vec4 pos);

    void setProjectionMatrix(float theta_w, float theta_h, float near, float far);

    glm::mat4 getProjectionMatrix();

    // Returns the aspect ratio of the camera.
    float getAspectRatio() const;

    void setAspectRatio(float ratio);

    // Returns the height angle of the camera in RADIANS.
    float getHeightAngle() const;

    void setHeightAngle(float angle);

    void updatePixelDimensions(int width, int height, float nearPlane, float farPlane);

    float getDx(int width) const;

    float getDy(int height) const;

    // Returns the focal length of this camera.
    // This is for the depth of field extra-credit feature only;
    // You can ignore if you are not attempting to implement depth of field.
    float getFocalLength() const;

    // Returns the focal length of this camera.
    // This is for the depth of field extra-credit feature only;
    // You can ignore if you are not attempting to implement depth of field.
    float getAperture() const;

    glm::vec4 getU() const;
    glm::vec4 getV() const;

    void translateCamera(std::string key, float distance);
    void rotateYaw(float deltaX);
    void rotatePitch(float deltaY);

    //void setCameraPath();
    std::vector<Keyframe> getKeyframes();
    void setCameraView(const glm::vec3& newPos, const glm::vec3& newLook);
    void setKeyframes(const std::vector<SceneCameraKeyframe>& keyframes);
private:
    glm::vec3 rotateVector(const glm::vec3 &v, const glm::vec3 &axis, float angle);
    glm::mat4 m_viewMatrix;
    glm::mat4 m_viewMatrixInverse;
    glm::mat4 m_projectionMatrix;
    glm::vec4 m_u;
    glm::vec4 m_v;
    glm::vec4 m_w;
    glm::vec4 m_look;
    glm::vec4 m_up;
    glm::vec4 m_pos;
    float m_heightAngle;
    float m_aspectRatio;
    float m_dx;
    float m_dy;

    // for camera paths
    std::vector<Keyframe> m_keyframes;
};
