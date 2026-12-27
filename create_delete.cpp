#include "create_delete.h"
#include <new>

RGBTRIPLE** create_image(int height, int width)
{
    // Check if height and width are valid
    if (height <= 0 || width <= 0)
    {
        return nullptr;
    }

    RGBTRIPLE** image = new(std::nothrow) RGBTRIPLE*[height];
    if (image == nullptr)
    {
        return nullptr;
    }

    for (int i = 0; i < height; i++)
    {
        image[i] = new(std::nothrow) RGBTRIPLE[width];
        if (image[i] == nullptr)
        {
            // Free previously allocated memory to prevent a memory leak
            for (int j = 0; j < i; j++)
            {
                delete[] image[j];
            }
            delete[] image;
            return nullptr;
        }
    }
    return image;
}

void delete_image(int height, RGBTRIPLE** image)
{
    if (image != nullptr)
    {
        for (int i = 0; i < height; i++)
        {
            delete[] image[i];
        }
        delete[] image;
    }
}

