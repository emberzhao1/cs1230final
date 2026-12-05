#pragma once

#include "raytracer/src/utils/rgba.h"
#include <QString>
#include <QImage>
#include <iostream>


namespace raytracer{
struct Image {
    RGBA* data;
    int width;
    int height;
};

Image* loadImageFromFile(std::string file);

}