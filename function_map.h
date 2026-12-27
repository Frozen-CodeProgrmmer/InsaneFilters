#include "filters.h"

#include <unordered_map>
#include <string>

std::unordered_map<std::string, void (*)(int, int, RGBTRIPLE**)> filters = {
    {"grayscale", grayscale},
    {"grayscale_lum", grayscale_lum},
    {"sepia", sepia},
    {"red_tint", red_tint},
    {"green_tint", green_tint},
    {"blue_tint", blue_tint},
    {"red_monochrome", red_monochrome},
    {"green_monochrome", green_monochrome},
    {"blue_monochrome", blue_monochrome},
    {"grayscale_red", grayscale_red},
    {"grayscale_green", grayscale_green},
    {"grayscale_blue", grayscale_blue},
    {"negative", negative},
    {"reflect", reflect},
    {"blur", blur},
    {"edge", edge},
    {"draw", draw}
};
