#pragma once
#include "raytracer/src/utils/imagereader.h"
#include "raytracer/src/utils/scenedata.h"
#include <vector>
#include <string>

namespace raytracer{

// Struct which contains data for a single primitive, to be used for rendering
struct RenderShapeData {
    ScenePrimitive primitive;
    glm::mat4 ctm; // the cumulative transformation matrix
    glm::mat4 inv_ctm;
    Image* texture;
    std::vector<Image*> mip_texture;
};

// Struct which contains all the data needed to render a scene
struct RenderData {
    SceneGlobalData globalData;
    SceneCameraData cameraData;

    std::vector<SceneLightData> lights;
    std::vector<RenderShapeData> shapes;
};

class SceneParser {
public:
    // Parse the scene and store the results in renderData.
    // @param filepath    The path of the scene file to load.
    // @param renderData  On return, this will contain the metadata of the loaded scene.
    // @return            A boolean value indicating whether the parse was successful.
    static bool parse(std::string filepath, RenderData &renderData, bool say_yes_to_mip);

private:
    static void Travel(glm::mat4 ctm, SceneNode* cur_node, RenderData& renderData, bool say_yes_to_mip);

};

}