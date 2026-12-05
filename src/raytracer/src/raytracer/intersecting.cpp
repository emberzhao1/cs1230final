#include "raytracer/src/raytracer/raytracescene.h"
#include <cmath>
#include <limits>
#include <vector>
#include <algorithm>
#include "raytracer/src/camera/camera.h"
#include "raytracer/src/raytracer/intersecting.h"

using namespace raytracer;
namespace raytracer {

float coordinate(float cam_pos_coor, float t, float cam_dir_coor) {
    return cam_pos_coor + (t * cam_dir_coor);
}

float u_for_round(glm::vec4 cam_pos, float t, glm::vec4 cam_dir) {
    float theta = std::atan2(coordinate(cam_pos.z, t, cam_dir.z), coordinate(cam_pos.x, t, cam_dir.x));

    float u;
    if (theta < 0) {
        u = -theta / (2 * glm::pi<float>());
    } else {
        u = 1 - theta / (2 * glm::pi<float>());
    }

    return u;
}

float v_for_sphere(glm::vec4 cam_pos, float t, glm::vec4 cam_dir) {
    float phi = std::asin(coordinate(cam_pos.y, t, cam_dir.y) / 0.5f);
    return (phi / glm::pi<float>() + 0.5f);
    
}

glm::vec3 find_dudx_for_round(glm::vec4 cam_pos, float t, glm::vec4 cam_dir) {
    float x = coordinate(cam_pos.x, t, cam_dir.x);
    float z = coordinate(cam_pos.z, t, cam_dir.z);

    return glm::vec3(1.0f / (2.0f * glm::pi<float>()) * (z / (x * x + z * z)), 0.0f, -1.0f / (2.0f * glm::pi<float>()) * (x / (x * x + z * z)));

}

Intersects calculateIntersect(glm::vec4 camera_pos, glm::vec4 camera_dir, RenderData& render_data) {

    std::vector<Intersects> t_result;
    for (const auto& shape : render_data.shapes) {
        // inputs in world space (I think)
        glm::vec4 cam_pos = shape.inv_ctm * camera_pos;
        glm::vec4 cam_dir = shape.inv_ctm * camera_dir;
        
        float a, b, c, theta;
        float u, v;
        Du_dp dudp;

        switch (shape.primitive.type) { // everything below done in object space (note to future self)
            case PrimitiveType::PRIMITIVE_CUBE: {// cube
                glm::vec4 t_vec = ((-cam_pos) + glm::vec4(0.5f)) / cam_dir;

                if (std::abs(coordinate(cam_pos.y, t_vec.x, cam_dir.y)) <= 0.5 && std::abs(coordinate(cam_pos.z, t_vec.x, cam_dir.z)) <= 0.5) {
                    glm::vec4 t_norm(((cam_pos.x > 0) ? 1 : -1), 0, 0, 0);
                    dudp = {glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f)};

                    t_result.push_back({shape.primitive.type, t_vec.x, t_norm, &shape, (cam_pos + (t_vec.x * cam_dir)), -(0.5f + coordinate(cam_pos.z, t_vec.x, cam_dir.z)), 0.5f + coordinate(cam_pos.y, t_vec.x, cam_dir.y), dudp});
                }      // Q1: why was the shape underwater?
                if (std::abs(coordinate(cam_pos.x, t_vec.y, cam_dir.x)) <= 0.5 && std::abs(coordinate(cam_pos.z, t_vec.y, cam_dir.z)) <= 0.5) {
                    dudp = {glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f)};

                    glm::vec4 t_norm(0, ((cam_pos.y > 0) ? 1 : -1), 0, 0);
                    t_result.push_back({shape.primitive.type, t_vec.y, t_norm, &shape, (cam_pos + (t_vec.y * cam_dir)), 0.5f + coordinate(cam_pos.x, t_vec.y, cam_dir.x), -(0.5f + coordinate(cam_pos.z, t_vec.y, cam_dir.z)), dudp});
                }
                if (std::abs(coordinate(cam_pos.y, t_vec.z, cam_dir.y)) <= 0.5 && std::abs(coordinate(cam_pos.x, t_vec.z, cam_dir.x)) <= 0.5) {
                    dudp = {glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)};

                    glm::vec4 t_norm(0, 0, ((cam_pos.z > 0) ? 1 : -1), 0);
                    t_result.push_back({shape.primitive.type, t_vec.z, t_norm, &shape, (cam_pos + (t_vec.z * cam_dir)), 0.5f + coordinate(cam_pos.x, t_vec.z, cam_dir.x), 0.5f + coordinate(cam_pos.y, t_vec.z, cam_dir.y), dudp});
                }

                t_vec = ((-cam_pos) + glm::vec4(-0.5f)) / cam_dir; // other side of cube
                               // A1: it was s-cube-adiving 😂🤣
                if (std::abs(coordinate(cam_pos.y, t_vec.x, cam_dir.y)) <= 0.5 && std::abs(coordinate(cam_pos.z, t_vec.x, cam_dir.z)) <= 0.5) {
                    dudp = {glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f)};

                    glm::vec4 t_norm(((cam_pos.x > 0) ? 1 : -1), 0, 0, 0);
                    t_result.push_back({shape.primitive.type, t_vec.x, t_norm, &shape, (cam_pos + (t_vec.x * cam_dir)), 0.5f + coordinate(cam_pos.z, t_vec.x, cam_dir.z), 0.5f + coordinate(cam_pos.y, t_vec.x, cam_dir.y), dudp});
                }
                if (std::abs(coordinate(cam_pos.x, t_vec.y, cam_dir.x)) <= 0.5 && std::abs(coordinate(cam_pos.z, t_vec.y, cam_dir.z)) <= 0.5) {
                    dudp = {glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)};

                    glm::vec4 t_norm(0, ((cam_pos.y > 0) ? 1 : -1), 0, 0);
                    t_result.push_back({shape.primitive.type, t_vec.y, t_norm, &shape, (cam_pos + (t_vec.y * cam_dir)), 0.5f + coordinate(cam_pos.x, t_vec.y, cam_dir.x), 0.5f + coordinate(cam_pos.z, t_vec.y, cam_dir.z), dudp});
                }
                if (std::abs(coordinate(cam_pos.y, t_vec.z, cam_dir.y)) <= 0.5 && std::abs(coordinate(cam_pos.x, t_vec.z, cam_dir.x)) <= 0.5) {
                    dudp = {glm::vec3(-1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)};

                    glm::vec4 t_norm(0, 0, ((cam_pos.z > 0) ? 1 : -1), 0);
                    t_result.push_back({shape.primitive.type, t_vec.z, t_norm, &shape, (cam_pos + (t_vec.z * cam_dir)), -(0.5f + coordinate(cam_pos.x, t_vec.z, cam_dir.x)), 0.5f + coordinate(cam_pos.y, t_vec.z, cam_dir.y), dudp});
                }

                break;}
            case PrimitiveType::PRIMITIVE_CONE: // cone
                a = (cam_dir.x * cam_dir.x) + (cam_dir.z * cam_dir.z) - (0.25f * (cam_dir.y * cam_dir.y));
                b = (2 * cam_pos.x * cam_dir.x) + (2 * cam_pos.z * cam_dir.z) - (0.5f * cam_pos.y * cam_dir.y) + (0.25f * cam_dir.y);
                c = (cam_pos.x * cam_pos.x) + (cam_pos.z * cam_pos.z) - (0.25f * cam_pos.y * cam_pos.y) + (0.25f * cam_pos.y) - (1.0f / 16.0f);
                // Q2: what's a baker's fav pastry?

                break;
            case PrimitiveType::PRIMITIVE_CYLINDER: // cylinder
                a = (cam_dir.x * cam_dir.x) + (cam_dir.z * cam_dir.z);
                b = 2 * ((cam_dir.x * cam_pos.x) + (cam_dir.z * cam_pos.z));
                c = (cam_pos.x * cam_pos.x) + (cam_pos.z * cam_pos.z) - 0.25;

                break;
            case PrimitiveType::PRIMITIVE_SPHERE: // sphere
                a = ((cam_dir.x * cam_dir.x) + (cam_dir.y * cam_dir.y) + (cam_dir.z * cam_dir.z));    
                b = 2 * ((cam_pos.x * cam_dir.x) + (cam_pos.y * cam_dir.y) + (cam_pos.z * cam_dir.z));
                c = (cam_pos.x * cam_pos.x) + (cam_pos.y * cam_pos.y) + (cam_pos.z * cam_pos.z) - 0.25;

                break;
        }

        if (shape.primitive.type != PrimitiveType::PRIMITIVE_CUBE) { // if shape not square
            float discriminant = (b * b) - (4 * a * c);

            if (discriminant < 0.0f) {
                continue;
            }

            float t = (-b + std::sqrt(discriminant)) / (2 * a);
            float t2 = (-b - std::sqrt(discriminant)) / (2 * a);

            switch (shape.primitive.type) {
                case PrimitiveType::PRIMITIVE_CONE: {// cone
                    // cone check tip: if at tip, pointing up (norm = 0, 1, 0 or whatnot)
                    if (coordinate(cam_pos.y, t, cam_dir.y) >= -0.5 && coordinate(cam_pos.y, t, cam_dir.y) <= 0.5) {
                        u = u_for_round(cam_pos, t, cam_dir);
                        dudp = {find_dudx_for_round(cam_pos, t, cam_dir), glm::vec3(0.0f, 1.0f, 0.0f)};

                        glm::vec4 cone_normt(2* coordinate(cam_pos.x, t, cam_dir.x), 0.25 - (0.5 * coordinate(cam_pos.y, t, cam_dir.y)), 2* (coordinate(cam_pos.z, t, cam_dir.z)), 0);

                        t_result.push_back({shape.primitive.type, t, cone_normt, &shape, (cam_pos + (t * cam_dir)), u, 0.5f + coordinate(cam_pos.y, t, cam_dir.y), dudp}); // first root
                    }  // A2: a s-cone 🥐🥖

                    if ((coordinate(cam_pos.y, t2, cam_dir.y)) >= -0.5 && (coordinate(cam_pos.y, t2, cam_dir.y)) <= 0.5) {
                        u = u_for_round(cam_pos, t2, cam_dir);
                        dudp = {find_dudx_for_round(cam_pos, t2, cam_dir), glm::vec3(0.0f, 1.0f, 0.0f)};

                        glm::vec4 cone_norm_t2(2* coordinate(cam_pos.x, t2, cam_dir.x), 0.25 - (0.5 * coordinate(cam_pos.y, t2, cam_dir.y)), 2* (coordinate(cam_pos.z, t2, cam_dir.z)), 0);
                        t_result.push_back({shape.primitive.type, t2, cone_norm_t2, &shape, (cam_pos + (t2 * cam_dir)), u, 0.5f + coordinate(cam_pos.y, t2, cam_dir.y), dudp});
                    } // checking t2 -> second root

                    float t3 = (-0.5 - cam_pos.y) / cam_dir.y;
                    if (pow((coordinate(cam_pos.x, t3, cam_dir.x)), 2) + pow((coordinate(cam_pos.z, t3, cam_dir.z)), 2) <= 0.25) {
                        dudp = {glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)};

                        t_result.push_back({shape.primitive.type, t3, glm::vec4(0, -1, 0, 0), &shape, (cam_pos + (t3 * cam_dir)),  0.5f + coordinate(cam_pos.x, t3, cam_dir.x), 0.5f + coordinate(cam_pos.z, t3, cam_dir.z), dudp});
                    } // checking bottom base

                    break;}
                case PrimitiveType::PRIMITIVE_CYLINDER: {// cylinder
                    if ((coordinate(cam_pos.y, t, cam_dir.y)) >= -0.5 && (coordinate(cam_pos.y, t, cam_dir.y)) <= 0.5) {
                        u = u_for_round(cam_pos, t, cam_dir);
                        dudp = {find_dudx_for_round(cam_pos, t, cam_dir), glm::vec3(0.0f, 1.0f, 0.0f)};

                        glm::vec4 cyl_normt(2* (coordinate(cam_pos.x, t, cam_dir.x)), 0.0f, 2* (coordinate(cam_pos.z, t, cam_dir.z)), 0);
                        t_result.push_back({shape.primitive.type, t, cyl_normt, &shape, (cam_pos + (t * cam_dir)), u, 0.5f + coordinate(cam_pos.y, t, cam_dir.y), dudp}); // first root
                    }

                    if (coordinate(cam_pos.y, t2, cam_dir.y) >= -0.5 && coordinate(cam_pos.y, t2, cam_dir.y) <= 0.5) {
                        u = u_for_round(cam_pos, t2, cam_dir);
                        dudp = {find_dudx_for_round(cam_pos, t2, cam_dir), glm::vec3(0.0f, 1.0f, 0.0f)};

                        glm::vec4 cyl_norm_t2(2* (coordinate(cam_pos.x, t2, cam_dir.x)), 0.0f, 2* (coordinate(cam_pos.z, t2, cam_dir.z)), 0);
                        t_result.push_back({shape.primitive.type, t2, cyl_norm_t2, &shape, (cam_pos + (t2 * cam_dir)), u, 0.5f + coordinate(cam_pos.y, t2, cam_dir.y), dudp});
                    } // checking t2 -> second root

                    float t3b = (-0.5 - cam_pos.y) / cam_dir.y;
                    if (pow((coordinate(cam_pos.x, t3b, cam_dir.x)), 2) + pow((coordinate(cam_pos.z, t3b, cam_dir.z)), 2) <= 0.25) {
                        dudp = {glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)};

                        t_result.push_back({shape.primitive.type, t3b, glm::vec4(0, -1, 0, 0), &shape, (cam_pos + (t3b * cam_dir)), 0.5f + coordinate(cam_pos.x, t3b, cam_dir.x), 0.5f + coordinate(cam_pos.z, t3b, cam_dir.z), dudp});
                    } // checking bottom base

                    float t4 = (0.5 - cam_pos.y) / cam_dir.y;
                    if (pow((coordinate(cam_pos.x, t4, cam_dir.x)), 2) + pow((coordinate(cam_pos.z, t4, cam_dir.z)), 2) <= 0.25) {
                        dudp = {glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f)};

                        t_result.push_back({shape.primitive.type, t4, glm::vec4(0, 1, 0, 0), &shape, (cam_pos + (t4 * cam_dir)), 0.5f + coordinate(cam_pos.x, t4, cam_dir.x), 0.5f - coordinate(cam_pos.z, t4, cam_dir.z), dudp});
                    } // checking top base

                    break;}
                case PrimitiveType::PRIMITIVE_SPHERE: {//sphere
                    glm::vec4 sphere_normt(2* (coordinate(cam_pos.x, t, cam_dir.x)), 2* (coordinate(cam_pos.y, t, cam_dir.y)), 2* (coordinate(cam_pos.z, t, cam_dir.z)), 0);
                    glm::vec4 sphere_norm_t2(2* (coordinate(cam_pos.x, t2, cam_dir.x)), 2* (coordinate(cam_pos.y, t2, cam_dir.y)), 2* (coordinate(cam_pos.z, t2, cam_dir.z)), 0);

                    v = v_for_sphere(cam_pos, t, cam_dir);
                    if (v == 0 || v == 0) {
                        u = 0.5;
                    } else {
                        u = u_for_round(cam_pos, t, cam_dir);
                    }

                    dudp = {find_dudx_for_round(cam_pos, t, cam_dir), glm::vec3(0.0f, (1.0f / (glm::pi<float>() * std::sqrt(0.25 - coordinate(cam_pos.y, t, cam_dir.y) * coordinate(cam_pos.y, t, cam_dir.y)))), 0.0f)};

                    t_result.push_back({shape.primitive.type, t, sphere_normt, &shape, (cam_pos + (t * cam_dir)), u, v, dudp});

                    v = v_for_sphere(cam_pos, t2, cam_dir);
                    if (v == 0 || v == 0) {
                        u = 0.5;
                    } else {
                        u = u_for_round(cam_pos, t2, cam_dir);
                    }

                    dudp = {find_dudx_for_round(cam_pos, t2, cam_dir), glm::vec3(0.0f, (1.0f / (glm::pi<float>() * std::sqrt(0.25 - coordinate(cam_pos.y, t2, cam_dir.y) * coordinate(cam_pos.y, t2, cam_dir.y)))), 0.0f)};

                    t_result.push_back({shape.primitive.type, t2, sphere_norm_t2, &shape, (cam_pos + (t2 * cam_dir)), u, v, dudp});
                    break;}


            }
        }
    }

    std::erase_if(t_result, [](Intersects intert) {
        return intert.t < 0; // throw out if t negative
    });

    if (t_result.empty()) {
        return Intersects{PrimitiveType::PRIMITIVE_CONE, 0.0f, glm::vec4(0), nullptr, glm::vec4(0), 0.0f, 0.0f, {}, false};
    } else {
    Intersects& min_pair = *std::min_element(t_result.begin(), t_result.end(), [](const Intersects& a, const Intersects& b) {
        return a.t < b.t;
    }); // finding minimum of all t's

    min_pair.intersect_pos = min_pair.rend_shape_data->ctm * min_pair.intersect_pos;

    min_pair.norm = glm::vec4(glm::normalize(glm::vec3(std::copysign(1.0f, glm::determinant(min_pair.rend_shape_data->ctm)) * glm::transpose(min_pair.rend_shape_data->inv_ctm) * min_pair.norm)), 0.0f);

    if (glm::dot(min_pair.norm, camera_dir) > 0.0f) {
        min_pair.norm *= -1.0f;
    }

    return min_pair;
    }
}
}