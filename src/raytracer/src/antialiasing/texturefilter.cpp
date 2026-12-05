#include "raytracer/src/antialiasing/texturefilter.h"
#include <cmath>
#include <vector>
#include "raytracer/src/utils/mippalette.h"


using namespace raytracer;


namespace raytracer{

// JOKE JOKE JOKE: what filter did this project apply on me (Karen)?

RGBA triangleFilter(int k, int j, float a, Image* input, int length, int width, bool vertical) {
    // k is size of source Image*, a is scaling ratio
    // k -> i, j stays same (j the hor or ver that's not being downsized)

    float weights_sum = 0.0f;
    glm::vec3 sum(0.0f);
    float center = k/a + (1-a)/(2*a);
    float radius = (a>1) ? 1 : 1/a; // if a>1, then radius = 1, else radius = 1/a
    float left = std::ceil(center - radius);
    float right = floor(center + radius);

    for (int i = left; i <= right; i++) {
        if (i < 0 || i >= length) {
            continue;
        }

        float g = (i - center < -radius || i - center > radius) ? 0 : (1 - std::fabs(i - center)/radius) / radius;
        
        int indx = j * width + i;
        if (vertical) {
            indx = i * width + j;
        }
        
        sum[0] += g * input->data[indx].r;
        sum[1] += g * input->data[indx].g;
        sum[2] += g * input->data[indx].b;
        weights_sum += g;
    }
    sum /= weights_sum;
    return RGBA{static_cast<uint8_t>(sum.r), static_cast<uint8_t>(sum.g), static_cast<uint8_t>(sum.b), 0};
}

// ANS ANS ANS: the cryangle filter

Image* downSample(Image* input, int width, int height, float scale) {
    int newWidth = width * scale;
    int newHeight = height * scale;
    Image* hor_output = new Image();
    hor_output->width = newWidth;
    hor_output->height = height;
    hor_output->data = new RGBA[hor_output->width * hor_output->height];
    Image* vert_output = new Image();
    vert_output->width = newWidth;
    vert_output->height = newHeight;
    vert_output->data = new RGBA[vert_output->width * vert_output->height];

    for (int j = 0; j < height; ++j) {
        for (int i = 0; i < newWidth; ++i) {
            hor_output->data[j * newWidth + i] = triangleFilter(i, j, scale, input, width, width, false);
        }
    }
    
    for (int m = 0; m < newWidth; ++m) {
        for (int n = 0; n < newHeight; ++n) {
            vert_output->data[n * newWidth + m] = triangleFilter(n, m, scale, hor_output, height, newWidth, true);
        }
    }
    return vert_output; // normalize somewhere??? -> nah
}

// STORE MIPMAP INTO RENDSHAPEDATA PRIMITIVE -> did
std::vector<Image*> generateMipmapChain(Image* original, int width, int height, float scale) {
    std::vector<Image*> mipmapChain; // DOUBLE CHECK Image* OR IAMGE* FOR INPUT ORIGINAL
    mipmapChain.push_back(original);

    Image* chain = downSample(original, width, height, scale);
    mipmapChain.push_back(chain);
    int chain_width = scale * width; // assuming our scale is an integer; otherwise, need to floor -> SCLAE IS 0.5f
    int chain_height = scale * height;
    float new_scale = scale * scale;

    while (chain_width > 1 && chain_height > 1) {
        chain = downSample(original, width, height, new_scale);
        mipmapChain.push_back(chain);
        chain_width *= scale;
        chain_height *= scale;
        new_scale *= scale;
    }
    return mipmapChain;
}

glm::vec4 mipmapping(Mipinfo mip_info, Intersects intersection, Rayderiv ddd_for_mip, TextureFilterType filtertype, bool use_debug_colors) {

    float dsdx = intersection.rend_shape_data->texture->width * intersection.rend_shape_data->primitive.material.textureMap.repeatU * glm::dot(mip_info.ddp.dudp, mip_info.dpdx);

    float dtdx = intersection.rend_shape_data->texture->height * intersection.rend_shape_data->primitive.material.textureMap.repeatV * glm::dot(mip_info.ddp.dvdp, mip_info.dpdx);

    float dsdy = intersection.rend_shape_data->texture->width * intersection.rend_shape_data->primitive.material.textureMap.repeatU * glm::dot(mip_info.ddp.dudp, mip_info.dpdy);

    float dtdy = intersection.rend_shape_data->texture->height * intersection.rend_shape_data->primitive.material.textureMap.repeatV * glm::dot(mip_info.ddp.dvdp, mip_info.dpdy);

    float x_lvl = std::sqrt(std::pow(dsdx, 2.0f) + std::pow(dtdx, 2.0f));
    float y_lvl = std::sqrt(std::pow(dsdy, 2.0f) + std::pow(dtdy, 2.0f));
    float lvl_diff = std::log2(std::max(x_lvl, y_lvl));

    int max_mip_levels;
    if (use_debug_colors) {
        max_mip_levels = mipPalette.size();
    } else {
        max_mip_levels = intersection.rend_shape_data->mip_texture.size();
    }

    int bigger_lvl = glm::clamp((int) floor(lvl_diff), 0, (int) max_mip_levels - 1);
    int smaller_lvl = glm::clamp(bigger_lvl + 1, 0, max_mip_levels - 1);

    if (filtertype == TextureFilterType::Nearest) {
        if (use_debug_colors) {
            RGBA c = mipPalette[smaller_lvl];
            return glm::vec4(c.r, c.g, c.b, 0.0f);
        }
        std::vector<float> smaller_uv_info = uvToCr(intersection, intersection.rend_shape_data->mip_texture[smaller_lvl]->width, intersection.rend_shape_data->mip_texture[smaller_lvl]->height);
        RGBA nearest_color = intersection.rend_shape_data->mip_texture[smaller_lvl]->data[(int) smaller_uv_info[2] * intersection.rend_shape_data->mip_texture[smaller_lvl]->width + (int) smaller_uv_info[0]];
        return glm::vec4(nearest_color.r, nearest_color.g, nearest_color.b, 0.0f);
    }

    RGBA smaller_color;
    if (use_debug_colors) {
        smaller_color = mipPalette[smaller_lvl];
    } else {
        std::vector<float> smaller_uv_info = uvToCr(intersection, intersection.rend_shape_data->mip_texture[smaller_lvl]->width, intersection.rend_shape_data->mip_texture[smaller_lvl]->height);
        smaller_color = bilinear(intersection, smaller_uv_info[2], smaller_uv_info[0], smaller_uv_info[3], smaller_uv_info[1], intersection.rend_shape_data->mip_texture[smaller_lvl]);
    }

    if (filtertype == TextureFilterType::Bilinear) {
        return glm::vec4(smaller_color.r, smaller_color.g, smaller_color.b, 0.0f);
    }


    RGBA bigger_color;
    if (use_debug_colors) {
        bigger_color = mipPalette[bigger_lvl];
    } else {
        std::vector<float> bigger_uv_info = uvToCr(intersection, intersection.rend_shape_data->mip_texture[bigger_lvl]->width, intersection.rend_shape_data->mip_texture[bigger_lvl]->height);
        bigger_color = bilinear(intersection, bigger_uv_info[2], bigger_uv_info[0], bigger_uv_info[3], bigger_uv_info[1], intersection.rend_shape_data->mip_texture[bigger_lvl]);
    }

    // JOKE JOKE JOKE: why did the programmer interrogate the colors?

    float alpha = lvl_diff - bigger_lvl;

    return glm::vec4(smaller_color.r * (alpha) + bigger_color.r * (1.0f - alpha),
        smaller_color.g * (alpha) + bigger_color.g * (1.0f - alpha),
        smaller_color.b * (alpha) + bigger_color.b * (1.0f - alpha),
        0.0f
    );

    // ANS ANS ANS: to get the whylinear filter

}
}