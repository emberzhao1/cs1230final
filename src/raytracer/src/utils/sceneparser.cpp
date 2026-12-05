#include "raytracer/src/utils/sceneparser.h"
#include "raytracer/src/utils/scenefilereader.h"
#include <glm/gtx/transform.hpp>
#include "raytracer/src/raytracer/raytracer.h"
#include "raytracer/src/antialiasing/texturefilter.h"

#include <chrono>
#include <iostream>

using namespace raytracer;

void SceneParser::Travel(glm::mat4 ctm, SceneNode* cur_node, RenderData& renderData, bool say_yes_to_mip) {
    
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
        Image* texture_data = nullptr;
        std::vector<Image*> mip_text;
        if (primitive->material.textureMap.isUsed) {
            texture_data = loadImageFromFile(primitive->material.textureMap.filename);
            if (say_yes_to_mip) {
                mip_text = generateMipmapChain(texture_data, texture_data->width, texture_data->height, 0.5f);
            } else {
                mip_text.push_back(texture_data);
            }
        }
        RenderShapeData node_data = {*primitive, ctm, glm::inverse(ctm), texture_data, mip_text};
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
            light->height};
        
        renderData.lights.push_back(light_data);
        }

for (SceneNode* child : cur_node->children) {
    Travel(ctm, child, renderData, say_yes_to_mip);
}        

}



bool SceneParser::parse(std::string filepath, RenderData& renderData, bool say_yes_to_mip) {
    ScenefileReader fileReader = ScenefileReader(filepath);
    bool success = fileReader.readJSON();
    if (!success) {
        return false;
    }

    renderData.globalData = fileReader.getGlobalData();
    renderData.cameraData = fileReader.getCameraData();


    SceneNode* root_node = fileReader.getRootNode();
    renderData.shapes.clear();
    renderData.lights.clear();

    Travel(glm::mat4(1.0f), root_node, renderData, say_yes_to_mip); // DOUBLE CHECK IF m_confgi can be accessed

    return true;
}
