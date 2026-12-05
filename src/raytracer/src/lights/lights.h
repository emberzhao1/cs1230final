#pragma once

#include <glm/glm.hpp>
#include <glm/gtx/vector_angle.hpp>
#include "raytracer/src/utils/ini_utils.h"
#include "raytracer/src/utils/rgba.h"
#include "raytracer/src/utils/scenedata.h"
#include "raytracer/src/utils/sceneparser.h"
#include "raytracer/src/raytracer/intersecting.h"
#include "raytracer/src/raytracer/raytracer.h"


namespace raytracer{
glm::vec4 phong(Intersects intersection, RenderData& render_data, glm::vec4 cam_dir, glm::vec4 norm, const RayTracer::Config& config, Rayderiv ddd_for_mip);

// glm::vec4 reflection(Intersects intersection, RenderData& render_data, glm::vec4 cam_dir, glm::vec4 norm, bool do_shadow, int depth, bool do_texture);

RGBA toRGBA(const glm::vec4 &illumination);

std::vector<float> uvToCr(Intersects intersection, int width, int height);
glm::vec4 texture(Intersects intersection, TextureFilterType filtertype, int width, int height);
RGBA findP_bilinear(Image* texture, float tx, int x1, int x2, int y);
RGBA bilinear(Intersects intersection, float r, float c, float hit_r, float hit_c, Image* texture);

}