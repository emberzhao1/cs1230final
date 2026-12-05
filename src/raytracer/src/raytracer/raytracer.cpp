#include "raytracer/src/raytracer/raytracer.h"
#include "raytracer/src/raytracer/raytracescene.h"
#include <cmath>
#include <limits>
#include <vector>
#include <algorithm>
#include "raytracer/src/camera/camera.h"
#include "raytracer/src/antialiasing/supersample.h"
#include "raytracer/src/antialiasing/texturefilter.h"

using namespace raytracer;

RayTracer::RayTracer(Config config) :
    m_config(config)
{}


Rayderiv RayTracer::make_ray_ddd(glm::vec4 cam_dir_vec, glm::vec4 u, glm::vec4 v, float dx, float dy) {
    float d_dot = glm::dot(cam_dir_vec, cam_dir_vec);

    glm::vec4 dddx = ((u * d_dot) - cam_dir_vec * glm::dot(cam_dir_vec, u)) / (float) std::pow(d_dot, 1.5); // with normalized d, aka d hat
    glm::vec4 dddy = ((v * d_dot) - cam_dir_vec * glm::dot(cam_dir_vec, v)) / (float) std::pow(d_dot, 1.5);

    return {dddx, dddy, dx, dy};
}


glm::vec4 RayTracer::traceRay(glm::vec4 cam_dir_vec, glm::vec4 cam_pos, RenderData& render_data, Rayderiv ddd_for_mip, int depth) {
    Intersects intersection = calculateIntersect(cam_pos, cam_dir_vec, render_data);
    if (!intersection.does_it_intersect) {
        return glm::vec4(0.0f);
    }

    glm::vec4 intersection_intensity = phong(intersection, render_data, cam_dir_vec, intersection.norm, m_config, ddd_for_mip);

    if (m_config.enableReflection) {
        if ((intersection.rend_shape_data->primitive.material.cReflective.x <= 0 && intersection.rend_shape_data->primitive.material.cReflective.y <= 0 && intersection.rend_shape_data->primitive.material.cReflective.z <= 0) || depth == 4) {
        // || or && ???
            return intersection_intensity;
        }

        glm::vec4 ref_ray = -glm::normalize(2.f * glm::dot(cam_dir_vec, intersection.norm) * intersection.norm - cam_dir_vec);
        // glm::vec4 ref_intensity = phong(ref_inter, render_data, ref_ray, ref_inter.norm, Config& config, mipmap_color);

        glm::vec4 ref_intensity = traceRay(ref_ray, intersection.intersect_pos + 0.0001f * intersection.norm, render_data, ddd_for_mip, depth+1);

        intersection_intensity += render_data.globalData.ks * intersection.rend_shape_data->primitive.material.cReflective * ref_intensity;
    }

    return intersection_intensity;
}


void RayTracer::render(RGBA *imageData, const RayTraceScene &scene) {

    int scene_wid = scene.width();
    int scene_hei = scene.height();

    Camera* camera = scene.getCamera();
    glm::vec4 cam_pos = camera->getInverseView() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);

    float V = 2 * std::tan(camera->getHeightAngle(scene.getCameraData()) / 2);
    float U = V * camera->getAspectRatio(scene);
    float k = 1.0f; // let k = 1
    float dx = U / scene_wid;
    float dy = V / scene_hei;
    glm::vec4 u_world = camera->getInverseView() * glm::vec4(dx, 0.0f, 0.0f, 0.0f);
    glm::vec4 v_world = camera->getInverseView() * glm::vec4(0.0f, dy, 0.0f, 0.0f);
    glm::vec4 intersection_intensity;

    RenderData render_data = scene.getRenderData();
    TextureFilterType texturefilter;

    for (int i = 0; i < scene_wid; ++i) {
        for (int j = 0; j < scene_hei; ++j) {

            if (m_config.enableSuperSample) { // DOUBLE CHECK x,y coor
                intersection_intensity = supersampling(((float)i / scene_wid) - 0.5, ((float)scene_hei - j) / scene_hei - 0.5, dx, dy, m_config.samplesPerPixel, render_data, U, V, k, camera->getInverseView(), cam_pos, *this, m_config); // includes afterIntersect

            } else {
                float x_pix = ((float)(i + 0.5) / scene_wid) - 0.5;
                float y_pix = ((float)scene_hei - 0.5 - j) / scene_hei - 0.5;

                glm::vec4 cam_dir_vec(x_pix * U, y_pix * V, -k, 0.0f);
                cam_dir_vec = camera->getInverseView() * cam_dir_vec; // change from cam space to world space now
                // cam_dir_vec -= cam_pos;
                
                Rayderiv ddd_for_mip = make_ray_ddd(cam_dir_vec, u_world, v_world, dx, dy);
                cam_dir_vec = glm::vec4(glm::normalize(glm::vec3(cam_dir_vec)), 0.0f);
                intersection_intensity = traceRay(cam_dir_vec, cam_pos, render_data, ddd_for_mip, 0);
            }
            imageData[(j * scene_wid) + i] = toRGBA(intersection_intensity);
        } 
    }
}