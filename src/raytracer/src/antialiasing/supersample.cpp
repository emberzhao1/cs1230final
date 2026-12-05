#include <cmath>
#include <random>
#include "raytracer/src/antialiasing/supersample.h"
#include "raytracer/src/raytracer/raytracescene.h"

using namespace raytracer;

namespace raytracer{

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<float> dis(0.0f, 1.0f);

glm::vec4 supersampling(float x, float y, float dx, float dy, int sampleppix, RenderData& render_data, float U, float V, float k, glm::mat4 invView, glm::vec4 cam_pos, RayTracer& raytracer, const RayTracer::Config& config) { // where x, y -> topleft of pix, NOT center
    float ssdx = dx / std::sqrt(sampleppix); // pix width divided
    float ssdy = dy / std::sqrt(sampleppix); // pix height divided
    glm::vec4 u_world = invView * glm::vec4(dx, 0.0f, 0.0f, 0.0f);
    glm::vec4 v_world = invView * glm::vec4(0.0f, dy, 0.0f, 0.0f);
    glm::vec4 final_avg(0.0f, 0.0f, 0.0f, 0.0f);
    glm::vec4 cam_dir_vec;
    Rayderiv ddd_for_mip = {glm::vec4(0.0f), glm::vec4(0.0f), 0.0f, 0.0f};

    // grid, stratified, random

    if (config.superSamplerPattern == SuperSamplerPattern::Random) {
        for (int n = 0; n < sampleppix; ++n) {
            cam_dir_vec = invView * glm::vec4(x*U + dis(gen)*dx, y*V + dis(gen)*dy, -k, 0.0f);
            
            if (config.enableMipMapping) {
                ddd_for_mip = raytracer.make_ray_ddd(cam_dir_vec, u_world, v_world, dx, dy);
            }

            cam_dir_vec = glm::vec4(glm::normalize(glm::vec3(cam_dir_vec)), 0.0f);
            final_avg += raytracer.traceRay(cam_dir_vec, cam_pos, render_data, ddd_for_mip, 0);
        }
    } else {
        for (float j = 0.0f; j < dy; j+=ssdy) { // in pix space
            for (float i = 0.0f; i < dx; i+=ssdx) {
                switch(config.superSamplerPattern) {
                    case SuperSamplerPattern::Grid: // grid
                        cam_dir_vec = invView * glm::vec4(x*U + i + ssdx/2, y*V + j + ssdy/2, -k, 0.0f);

                        if (config.enableMipMapping) {
                            ddd_for_mip = raytracer.make_ray_ddd(cam_dir_vec, u_world, v_world, ssdx, ssdy);
                        }
                        
                        cam_dir_vec = glm::vec4(glm::normalize(glm::vec3(cam_dir_vec)), 0.0f);
                        final_avg += raytracer.traceRay(cam_dir_vec, cam_pos, render_data, ddd_for_mip, 0);
                        break;
                    case SuperSamplerPattern::Stratified: // stratified
                        cam_dir_vec = invView * glm::vec4(x*U + i + dis(gen)*ssdx, y*V + j + dis(gen)*ssdy, -k, 0.0f);
                        
                        if (config.enableMipMapping) {
                            ddd_for_mip = raytracer.make_ray_ddd(cam_dir_vec, u_world, v_world, ssdx, ssdy);
                        }
                        
                        cam_dir_vec = glm::vec4(glm::normalize(glm::vec3(cam_dir_vec)), 0.0f);
                        final_avg += raytracer.traceRay(cam_dir_vec, cam_pos, render_data, ddd_for_mip, 0);
                        break;
                }
            }   
        }
    }
    
    return final_avg / (float) sampleppix;
}

}