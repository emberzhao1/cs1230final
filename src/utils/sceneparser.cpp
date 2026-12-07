#include "sceneparser.h"
#include "scenefilereader.h"
#include <glm/gtx/transform.hpp>

#include <chrono>
#include <iostream>


void SceneParser::Travel(glm::mat4 ctm, SceneNode* cur_node, RenderData& renderData) {
    
    for (auto transformation : cur_node->transformations) {
        switch (transformation->type) {
            case TransformationType::TRANSFORMATION_TRANSLATE: {
                ctm *= glm::translate(transformation->translate);
                break;
            }
            case TransformationType::TRANSFORMATION_SCALE: {
                ctm *= glm::scale(transformation->scale);
                break;
            }
            case TransformationType::TRANSFORMATION_ROTATE: {
                ctm *= glm::rotate(transformation->angle, transformation->rotate);
                break;
            }
            case TransformationType::TRANSFORMATION_MATRIX: {
                ctm *= transformation->matrix;
                break;
            }
        }
    }

    for (auto primitive : cur_node->primitives) {
        RenderShapeData node_data = {*primitive, ctm}; // inverse ctm if necessary
        renderData.shapes.push_back(node_data);
    }

    for (auto light : cur_node->lights) {
        SceneLightData light_data = {
            light->id,
            light->type,
            light->color,
            light->function,
            ctm * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f),
            glm::normalize(ctm * light->dir),
            light->penumbra,
            light->angle,
            light->width,
            light->height,
            light->crep};
        
        renderData.lights.push_back(light_data);
        }

for (SceneNode* child : cur_node->children) {
    Travel(ctm, child, renderData);
}        

}

bool SceneParser::parse(std::string filepath, RenderData& renderData) {
    ScenefileReader fileReader = ScenefileReader(filepath);
    bool success = fileReader.readJSON();
    if (!success) {
        return false;
    }

    renderData.globalData = fileReader.getGlobalData();
    renderData.cameraData = fileReader.getCameraData();
    renderData.cameraKeyframes = fileReader.getCameraKeyframes();


    SceneNode* root_node = fileReader.getRootNode();
    renderData.shapes.clear();
    renderData.lights.clear();

    Travel(glm::mat4(1.0f), root_node, renderData);

    return true;
}
