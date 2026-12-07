#include <cmath>
#include <vector>
#include <algorithm>
#include "raytracer/src/lights/lights.h"
#include "raytracer/src/raytracer/raytracescene.h"
#include "raytracer/src/utils/imagereader.h"
#include "raytracer/src/raytracer/raytracer.h"
#include "raytracer/src/antialiasing/texturefilter.h"

using namespace raytracer;

namespace raytracer {


float distance(glm::vec4 pos1, glm::vec4 pos2) {
    float distance = std::sqrt(pow((pos1.x - pos2.x), 2) + pow((pos1.y - pos2.y), 2) + pow((pos1.z - pos2.z), 2));

    return distance;
}

glm::vec4 phong(Intersects intersection, RenderData& render_data, glm::vec4 cam_dir_vec, glm::vec4 norm, const RayTracer::Config& config, Rayderiv ddd_for_mip) {

// cam_dir IS ALR NORMALIZED

    glm::vec4 illumination = (render_data.globalData.ka * intersection.rend_shape_data->primitive.material.cAmbient);

    glm::vec4 diffuse_term = (render_data.globalData.kd * intersection.rend_shape_data->primitive.material.cDiffuse);

    if (config.enableTextureMap && intersection.rend_shape_data->primitive.material.textureMap.isUsed) {
        if (config.enableMipMapping) {
            float dtdx = glm::dot(-intersection.norm, intersection.t * ddd_for_mip.dddx) / glm::dot(intersection.norm, cam_dir_vec); //cam_dir_vec now in world space
            float dtdy = glm::dot(-intersection.norm, intersection.t * ddd_for_mip.dddy) / glm::dot(intersection.norm, cam_dir_vec);

            Mipinfo equ_for_mip = {};
            // Mipinfo equ_for_mip = {(intersection.rend_shape_data->inv_ctm * (intersection.t * ddd_for_mip.dddx + dtdx * cam_dir_vec)).xyz(), (intersection.rend_shape_data->inv_ctm * (intersection.t * ddd_for_mip.dddy + dtdy * cam_dir_vec)).xyz(), intersection.dudp}; // finding dpdx, dpdy, and dudp ro something like that
                // Mipmapping(equ_for_mip)

            glm::vec4 mipmap_color = mipmapping(equ_for_mip, intersection, ddd_for_mip, config.textureFilterType, config.mipDebugColors);

            diffuse_term = (1 - intersection.rend_shape_data->primitive.material.blend) * diffuse_term + intersection.rend_shape_data->primitive.material.blend * mipmap_color / 255.f; // MIPMAP
        } else {
            diffuse_term = (1 - intersection.rend_shape_data->primitive.material.blend) * diffuse_term + intersection.rend_shape_data->primitive.material.blend * texture(intersection, config.textureFilterType, intersection.rend_shape_data->texture->width, intersection.rend_shape_data->texture->height) / 255.f;
        }
    }

    glm::vec4 specular_term = (render_data.globalData.ks * intersection.rend_shape_data->primitive.material.cSpecular);

    for (const auto& light : render_data.lights) {
        // cast ray in light pos direction
        glm::vec4 light_dir =  glm::normalize(light.pos - intersection.intersect_pos);

        if (light.type == LightType::LIGHT_DIRECTIONAL) {
            light_dir = -light.dir;
        }

        Intersects shadow_intersection;
        bool is_shadow = false;
        if (config.enableShadow) {
            shadow_intersection = calculateIntersect(intersection.intersect_pos + 0.0001f * norm, light_dir, render_data);

            if (shadow_intersection.does_it_intersect) {
                if (light.type == LightType::LIGHT_DIRECTIONAL) {
                    is_shadow = true;
                } else if (shadow_intersection.t < distance(light.pos, intersection.intersect_pos)) {
                    is_shadow = true;
                }
            }
        }
        // CAN CHANGE cpp so that whenever it intersects an object, break intersecting and return false right away -> WAIT actually prob won't save a lot

        if (not is_shadow) { // if intersection is not blocked by an object (so if no shadow)

            glm::vec4 L_term = glm::normalize(light_dir);
            float L_norm_dot = std::max(0.0f, glm::dot(L_term, norm));
            glm::vec4 diffuse_comp = diffuse_term * L_norm_dot;

            glm::vec4 R_term = - L_term + 2.0f * L_norm_dot * norm;
            glm::vec4 spec_comp = specular_term * static_cast<float>(pow(std::max(0.0f, glm::dot(-cam_dir_vec, R_term)), intersection.rend_shape_data->primitive.material.shininess));

            float fatt;

            if (light.type == LightType::LIGHT_DIRECTIONAL) {
                fatt = 1.0f;
            } else {
                float dist = distance(intersection.intersect_pos, light.pos);
                fatt = std::min(1.0f, 1.0f / (light.function[0] + (light.function[1] * dist) + (light.function[2] * dist * dist)));
            }

            glm::vec4 light_intensity = light.color;

            if (light.type == LightType::LIGHT_SPOT) {
                float x = glm::angle(light.dir, -L_term);
                if (x > light.angle) {
                    light_intensity = glm::vec4(0.0f);
                }
                if (x > (light.angle - light.penumbra) && x <= light.angle) {
                    float falloff = -2 * pow(((x - light.angle + light.penumbra) / (light.penumbra)), 3) + 3 * pow(((x - light.angle + light.penumbra) / light.penumbra), 2);

                    light_intensity = light.color * (1 - falloff);
                }
            }

            illumination += fatt * light_intensity * (diffuse_comp + spec_comp);
        }
    }  
    return illumination; // intensity in vec4 float
}


std::vector<float> uvToCr(Intersects intersection, int width, int height) {
    float hit_c = intersection.u * width * intersection.rend_shape_data->primitive.material.textureMap.repeatU;

    hit_c = std::fmod(hit_c, width);
    if (hit_c < 0.0f) {
        hit_c += width;
    }
    float c = floor(hit_c);
    

    if (intersection.u == 1) {
        c = width - 1;
    }
    
    // convert with ctm to world space (do u, v in object space, then convert after)

    float hit_r = (1 - intersection.v) * height * intersection.rend_shape_data->primitive.material.textureMap.repeatV;

    hit_r = std::fmod(hit_r, width);
    if (hit_r < 0.0f) {
        hit_r += width;
    }
    float r = floor(hit_r);

    if (intersection.v == 0) {
        r = height - 1;
    }

    return std::vector<float>{c, hit_c, r, hit_r};
}

glm::vec4 texture(Intersects intersection, TextureFilterType filtertype, int width, int height) {

    std::vector<float> uv_info = uvToCr(intersection, intersection.rend_shape_data->texture->width, intersection.rend_shape_data->texture->height); //where uv_info has (c, hit_c, r, hit_r)

    RGBA color;

    if (filtertype == TextureFilterType::Bilinear) {
        color = bilinear(intersection, uv_info[2], uv_info[0], uv_info[3], uv_info[1], intersection.rend_shape_data->texture);
    } else {
        color = intersection.rend_shape_data->texture->data[static_cast<int>(uv_info[2] * intersection.rend_shape_data->texture->width + uv_info[0])];
    }
    return glm::vec4(color.r, color.g, color.b, 0.0f);
}


RGBA findP_bilinear(Image* texture, float tx, int x1, int x2, int y) {
    // float p1 = (1 - tx) * color.r + tx * miplvl[r * width + next_c];

    float p1r = (1 - tx) * texture->data[static_cast<int>(y * texture->width + x1)].r + tx * texture->data[static_cast<int>(y * texture->width + x2)].r;
    float p1g = (1 - tx) * texture->data[static_cast<int>(y * texture->width + x1)].g + tx * texture->data[static_cast<int>(y * texture->width + x2)].g;
    float p1b = (1 - tx) * texture->data[static_cast<int>(y * texture->width + x1)].b + tx * texture->data[static_cast<int>(y * texture->width + x2)].b;

    return RGBA{static_cast<uint8_t>(p1r), static_cast<uint8_t>(p1g), static_cast<uint8_t>(p1b), 0};
}

RGBA bilinear(Intersects intersection, float r, float c, float hit_r, float hit_c, Image* texture) {
    // width as intersection.rend_shape_data->texture->width
    // height as intersection.rend_shape_data->texture->height
    // assumign that c, r are always floor(hit_c) and floor(hit_r)

    float next_c = c + 1;
    float next_r = r + 1;
    if (c + 1 >= texture->width) {
        next_c = 0;
    }
    if (r + 1 >= texture->height) {
        next_r = 0;
    }

    float tx = (hit_c - c); // interpolate
    float ty = (hit_r - r);

    RGBA p1 = findP_bilinear(texture, tx, c, next_c, r);
    RGBA p2 = findP_bilinear(texture, tx, c, next_c, next_r);

    float r_color = (float) (1 - ty) * p1.r + ty * p2.r;
    float g_color = (float) (1 - ty) * p1.g + ty * p2.g;
    float b_color = (float) (1 - ty) * p1.b + ty * p2.b;

    return RGBA{static_cast<uint8_t>(r_color), static_cast<uint8_t>(g_color), static_cast<uint8_t>(b_color), 0};
}

RGBA toRGBA(const glm::vec4 &illumination) {
    glm::vec<4, uint8_t> clamped = floor(glm::clamp(illumination, 0.0f, 1.0f) * 255.f);

    return RGBA{clamped.x, clamped.y, clamped.z, 255};
}
}