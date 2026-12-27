#pragma once
#include "filters.h"

RGBTRIPLE** create_image(LONG height, LONG width);
void delete_image(int height, RGBTRIPLE** image);
