#pragma once

#include <glm/glm.hpp>
#include "raytracer/src/utils/rgba.h"
#include "raytracer/src/raytracer/intersecting.h"
#include "raytracer/src/lights/lights.h"


namespace raytracer{
std::vector<Image*> generateMipmapChain(Image* original, int width, int height, float scale);
glm::vec4 mipmapping(Mipinfo mip_info, Intersects intersection, Rayderiv ddd_for_mip, TextureFilterType filtertype, bool use_debug_colors);

}