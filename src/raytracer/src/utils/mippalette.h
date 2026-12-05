#ifndef MIPPALETTE_H
#define MIPPALETTE_H

#include "raytracer/src/utils/rgba.h"
#include <array>


namespace raytracer{
inline const std::array<RGBA, 20> mipPalette = {
    RGBA{220, 50, 47},   // 0  red
    RGBA{255, 140, 0},   // 1  orange
    RGBA{235, 200, 0},   // 2  yellow
    RGBA{90, 190, 50},   // 3  green
    RGBA{0, 180, 180},   // 4  cyan
    RGBA{40, 110, 220},  // 5  blue
    RGBA{150, 80, 210},  // 6  violet
    RGBA{220, 70, 180},  // 7  magenta
    RGBA{255, 255, 255}, // 8  white
    RGBA{120, 120, 120}, // 9  gray
    RGBA{220, 50, 47},   // 10 red
    RGBA{255, 140, 0},   // 11 orange
    RGBA{235, 200, 0},   // 12 yellow
    RGBA{90, 190, 50},   // 13 green
    RGBA{0, 180, 180},   // 14 cyan
    RGBA{40, 110, 220},  // 15 blue
    RGBA{150, 80, 210},  // 16 violet
    RGBA{220, 70, 180},  // 17 magenta
    RGBA{255, 255, 255}, // 18 white
    RGBA{120, 120, 120}, // 19 gray
};

}
#endif