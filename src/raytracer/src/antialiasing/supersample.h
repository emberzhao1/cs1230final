#pragma once

#include <glm/glm.hpp>
#include "raytracer/src/utils/scenedata.h"
#include "raytracer/src/lights/lights.h"
#include "raytracer/src/camera/camera.h"
#include "raytracer/src/raytracer/raytracer.h"


namespace raytracer{
glm::vec4 supersampling(float x, float y, float dx, float dy, int sampleppix, RenderData& render_data, float U, float V, float k, glm::mat4 invView, glm::vec4 cam_pos, RayTracer& raytracer, const RayTracer::Config& config);

}