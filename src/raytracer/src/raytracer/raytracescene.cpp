#include <stdexcept>
#include "raytracer/src/raytracer/raytracescene.h"
#include "raytracer/src/utils/sceneparser.h"
#include "raytracer/src/camera/camera.h"

using namespace raytracer;

RayTraceScene::RayTraceScene(int width, int height, const RenderData &metaData)
    : rend_data(metaData),
    m_width(width),
    m_height(height)
{
    // Optional TODO: implement this. Store whatever you feel is necessary.
    this->camera = new Camera(metaData.cameraData);
    // cam.viewMatrix
}

const int& RayTraceScene::width() const {
    // Optional TODO: implement the getter or make your own design
    return m_width;
}

const int& RayTraceScene::height() const {
    // Optional TODO: implement the getter or make your own design
    return m_height;
}

const SceneGlobalData& RayTraceScene::getGlobalData() const {
    // Optional TODO: implement the getter or make your own design
    return rend_data.globalData;
}

Camera* RayTraceScene::getCamera() const {
    // Optional TODO: implement the getter or make your own design
    return camera;
}

const RenderData& RayTraceScene::getRenderData() const {
    return rend_data;
}

const SceneCameraData& RayTraceScene::getCameraData() const {
    return rend_data.cameraData;
}
