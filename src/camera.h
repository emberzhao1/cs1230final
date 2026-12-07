#pragma once

#include <glm/glm.hpp>
#include "utils/scenedata.h"
#include "settings.h"

// A class representing a virtual camera.

// Feel free to make your own design choices for Camera class, the functions below are all optional / for your convenience.
// You can either implement and use these getters, or make your own design.
// If you decide to make your own design, feel free to delete these as TAs won't rely on them to grade your assignments.

class Camera {
public:
    // FOR CAMERA PATH
    struct Keyframe {
        glm::vec3 position;
        glm::vec3 lookAt;
        float time;
    };

    void translateCamera(std::string key, float distance);
    void rotateYaw(float deltaX);
    void rotatePitch(float deltaY);
    std::vector<Keyframe> getKeyframes();
    void setCameraView(const glm::vec3& newPos, const glm::vec3& newLook);
    glm::mat4 getProjectionMatrix(){return m_projection;};
    void setKeyframes(const std::vector<SceneCameraKeyframe>& keyframes); // TODO

    // Returns the view matrix for the current camera settings.
    // You might also want to define another function that return the inverse of the view matrix.
    glm::mat4 getViewMatrix() const;

    glm::mat4 getInverseView() const;
    // inverse view matrix

    glm::mat4 getVP() const;

    void setAspectRatio(int w, int h);

    // Returns the aspect ratio of the camera.
    float getAspectRatio() const;

    // Returns the height angle of the camera in RADIANS.
    float getHeightAngle(const SceneCameraData &cam_data) const;

    // Returns the focal length of this camera.
    // This is for the depth of field extra-credit feature only;
    // You can ignore if you are not attempting to implement depth of field.
    float getFocalLength(const SceneCameraData &cam_data) const;

    // Returns the focal length of this camera.
    // This is for the depth of field extra-credit feature only;
    // You can ignore if you are not attempting to implement depth of field.
    float getAperture(const SceneCameraData &cam_data) const;

    // Camera(SceneCameraData cam_data);

    void setMatrix(SceneCameraData cam_data);
    // void setVM(glm::mat4 view);
    glm::vec4 clipToLight(glm::vec4 clip_coor, glm::mat4 lightViewMatrix);
    glm::mat4 calcViewMatrix(glm::vec4 look, glm::vec4 up, glm::vec4 pos);

    glm::mat4 viewMatrix;
    float aspectRatio;
    int cam_height;
    int cam_width;

private:

    glm::mat4 invViewMatrix;
    glm::mat4 m_projection;
    glm::mat4 VP;
    glm::mat4 inv_projection;

    // FOR CAMERA PATH
    glm::vec3 rotateVector(const glm::vec3 &v, const glm::vec3 &axis, float angle);
    std::vector<Keyframe> m_keyframes;
    glm::vec4 m_look;
    glm::vec4 m_up;
    glm::vec4 m_pos;

};
