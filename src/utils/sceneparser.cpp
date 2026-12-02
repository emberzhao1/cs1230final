#include "sceneparser.h"
#include "scenefilereader.h"
#include <glm/gtx/transform.hpp>

#include <chrono>
#include <iostream>

bool SceneParser::parse(std::string filepath, RenderData &renderData) {
    ScenefileReader fileReader = ScenefileReader(filepath);
    bool success = fileReader.readJSON();
    if (!success) {
        return false;
    }

    // populate renderData with global data, lights, and camera data
    renderData.globalData = fileReader.getGlobalData();
    renderData.cameraData = fileReader.getCameraData();
    renderData.cameraKeyframes = fileReader.getCameraKeyframes();
    auto root = fileReader.getRootNode();
    renderData.shapes.clear();
    renderData.lights.clear();
    glm::mat4 CTM = glm::mat4(1.0f);

    // populate renderData's list of primitives and their transforms.
    dfs(*root, CTM, renderData);
    return true;
}

void SceneParser::dfs(SceneNode& node, glm::mat4 CTM, RenderData& renderData){
    glm::mat4 nodeTransform(1.0f);
    // loop through each transformation in the scene
    for (SceneTransformation* transformation: node.transformations){
        glm::mat4 tMat(1.0);
        // set tMat to transformation type
        if (transformation->type == TransformationType::TRANSFORMATION_TRANSLATE){
            tMat = glm::translate(transformation->translate);
        } else if (transformation->type == TransformationType::TRANSFORMATION_SCALE){
            tMat = glm::scale(transformation->scale);
        } else if (transformation->type == TransformationType::TRANSFORMATION_ROTATE){
            tMat = glm::rotate(transformation->angle,transformation->rotate);
        } else if (transformation->type == TransformationType::TRANSFORMATION_MATRIX){
            tMat = transformation->matrix;
        }
        // multiply the node tranformation by the transformation matrix
        nodeTransform = nodeTransform * tMat;
    }
    // multiply the current ctm with the node transformation matrix
    glm::mat4 accumulatedCTM = CTM * nodeTransform;
    // create shape for each primitive in the scene
    for (ScenePrimitive* primitive: node.primitives){
        RenderShapeData shape;
        shape.ctm = accumulatedCTM;
        shape.primitive = *primitive;
        renderData.shapes.push_back(shape);
    }
    // create scene light data for each light in the scene
    for (SceneLight* light: node.lights){
        SceneLightData data;
        data.angle = light->angle;
        data.color = light->color;
        data.dir = accumulatedCTM * light->dir;
        data.function = light->function;
        data.height = light->height;
        data.id = light->id;
        data.penumbra = light->penumbra;
        data.type = light->type;
        data.width = light->width;

        data.pos = accumulatedCTM * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

        renderData.lights.push_back(data);
    }
    // recursively call dfs for each child
    for (SceneNode* child: node.children){
        dfs(*child, accumulatedCTM, renderData);
    }
}
