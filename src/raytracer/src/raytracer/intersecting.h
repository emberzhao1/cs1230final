#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include "raytracer/src/utils/ini_utils.h"
#include "raytracer/src/utils/rgba.h"
#include "raytracer/src/utils/scenedata.h"
#include "raytracer/src/utils/sceneparser.h"


namespace raytracer{
struct Du_dp {
    glm::vec3 dudp;
    glm::vec3 dvdp;
};

struct Intersects {
    PrimitiveType shape_type; // not sure if needed for illluminate, here just in case
    float t;
    glm::vec4 norm;
    const RenderShapeData* rend_shape_data;
    glm::vec4 intersect_pos; // in world space
    float u;
    float v;
    Du_dp dudp;
    bool does_it_intersect = true;
};

glm::vec3 find_dudx_for_round(glm::vec4 cam_pos, float t, glm::vec4 cam_dir);

Intersects calculateIntersect(glm::vec4 camera_pos, glm::vec4 camera_dir, RenderData& render_data);

}