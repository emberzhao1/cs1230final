#pragma once

#include <glm/glm.hpp>
#include "raytracer/src/utils/ini_utils.h"
#include "raytracer/src/utils/rgba.h"
#include "raytracer/src/utils/scenedata.h"
#include "raytracer/src/utils/sceneparser.h"
#include "raytracer/src/raytracer/intersecting.h"

#define RAY_TRACE_MAX_DEPTH 4
#define RAY_TRACE_DEFAULT_SPP 64

// A forward declaration for the RaytraceScene class

namespace raytracer{

class RayTraceScene;
class Intersecting;

struct Rayderiv {
    glm::vec4 dddx;
    glm::vec4 dddy;
    float dx;
    float dy;
};

// A class representing a ray-tracer

class RayTracer
{
public:
    struct Config {
        bool enableShadow        = false;
        bool enableReflection    = false;
        bool enableRefraction    = false;
        bool enableTextureMap    = false;
        TextureFilterType textureFilterType = TextureFilterType::Nearest;
        bool enableParallelism   = false;
        bool enableSuperSample   = false;
        bool enableAcceleration  = false;
        bool enableDepthOfField  = false;
        int maxRecursiveDepth    = RAY_TRACE_MAX_DEPTH;
        int samplesPerPixel      = RAY_TRACE_DEFAULT_SPP;
        SuperSamplerPattern superSamplerPattern = SuperSamplerPattern::Grid;
        bool onlyRenderNormals   = false;
        bool enableMipMapping    = false;
        bool mipDebugColors = false;
    };
    
public:
    RayTracer(Config config);

    // Renders the scene synchronously.
    // The ray-tracer will render the scene and fill imageData in-place.
    // @param imageData The pointer to the imageData to be filled.
    // @param scene The scene to be rendered.
    void render(RGBA *imageData, const RayTraceScene &scene);
    Rayderiv make_ray_ddd(glm::vec4 cam_dir_vec, glm::vec4 u, glm::vec4 v, float dx, float dy);
    glm::vec4 traceRay(glm::vec4 cam_dir_vec, glm::vec4 cam_pos, RenderData& render_data, Rayderiv ddd_for_mip, int depth);
private:
    const Config m_config;

};

struct Mipinfo {
    glm::vec3 dpdx;
    glm::vec3 dpdy;
    Du_dp ddp;
};

}