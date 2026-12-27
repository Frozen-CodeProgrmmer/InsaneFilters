#include "create_delete.h"
#include <cmath>

void grayscale(int height, int width, RGBTRIPLE** image)
{
	// find the average RGB value across all pixels
	// set each rgb value to the (int) average
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			int total = image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue;
			float avg = total / static_cast<float>(3);
			image[i][j].rgbtRed = round(avg);
			image[i][j].rgbtGreen = round(avg);
			image[i][j].rgbtBlue = round(avg);
		}
	}
}

void grayscale_lum(int height, int width, RGBTRIPLE** image)
{
	// This grayscale algorithm takes into account the perceived luminance of colors by the human eye.
	// The human eye is more sensitive to green light than red and least sensitive to blue.

	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			// Calculate the luminance value using the weighted average
			float luminance = (image[i][j].rgbtRed * 0.299) +
							  (image[i][j].rgbtGreen * 0.587) +
							  (image[i][j].rgbtBlue * 0.114);

			// Set all channels to the luminance value (grayscale effect)
			int gray_value = round(luminance);
			image[i][j].rgbtRed = gray_value;
			image[i][j].rgbtGreen = gray_value;
			image[i][j].rgbtBlue = gray_value;
		}
	}
}


void sepia(int height, int width, RGBTRIPLE** image)
{
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			float sepiaRed = 0.393 * image[i][j].rgbtRed + 0.769 * image[i][j].rgbtGreen + 0.189 * image[i][j].rgbtBlue;
			float sepiaGreen = 0.349 * image[i][j].rgbtRed + 0.686 * image[i][j].rgbtGreen + 0.168 * image[i][j].rgbtBlue;
			float sepiaBlue = 0.272 * image[i][j].rgbtRed + 0.534 * image[i][j].rgbtGreen + 0.131 * image[i][j].rgbtBlue;

			image[i][j].rgbtRed = sepiaRed > 255 ? 255 : round(sepiaRed);
			image[i][j].rgbtGreen = sepiaGreen > 255 ? 255 : round(sepiaGreen);
			image[i][j].rgbtBlue = sepiaBlue > 255 ? 255 : round(sepiaBlue);
		}
	}
}

void red_tint(int height, int width, RGBTRIPLE** image)
{
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			int new_red = image[i][j].rgbtRed + 50;

			image[i][j].rgbtRed = new_red > 255 ? 255 : new_red;
		}
	}
}

void green_tint(int height, int width, RGBTRIPLE** image)
{
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			int new_green = image[i][j].rgbtGreen + 50;

			image[i][j].rgbtGreen = new_green > 255 ? 255 : new_green;
		}
	}
}

void blue_tint(int height, int width, RGBTRIPLE** image)
{
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			int new_blue = image[i][j].rgbtBlue + 50;

			image[i][j].rgbtBlue = new_blue > 255 ? 255 : new_blue;
		}
	}
}

void red_monochrome(int height, int width, RGBTRIPLE** image)
{
	// this algorithm transforms the image into a red monochromactic image
	// every colour channels is reduced to zero except for the red channel, which remains unchanged
	// the green and blue versions are implemented below this function

	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			// leave the red channel unchanged and reduce the other channels to 0
			image[i][j].rgbtGreen = 0;
			image[i][j].rgbtBlue = 0;
		}
	}
}

void green_monochrome(int height, int width, RGBTRIPLE** image)
{
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			image[i][j].rgbtRed = 0;
			image[i][j].rgbtBlue = 0;
		}
	}
}

void blue_monochrome(int height, int width, RGBTRIPLE** image)
{
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			image[i][j].rgbtGreen = 0;
			image[i][j].rgbtRed = 0;
		}
	}
}

void grayscale_red(int height, int width, RGBTRIPLE** image)
{
	// Loop over each pixel in the image
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			// If the red channel is significantly higher than green and blue
			if (image[i][j].rgbtRed > image[i][j].rgbtBlue + 50 && image[i][j].rgbtRed > image[i][j].rgbtGreen + 50)
			{
				// Leave the red channel unchanged and set green and blue to 0
				image[i][j].rgbtGreen = 0;
				image[i][j].rgbtBlue = 0;
			}
			else
			{
				// Standard grayscale operation
				int total = image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue;
				float avg = total / static_cast<float>(3);
				image[i][j].rgbtRed = round(avg);
				image[i][j].rgbtGreen = round(avg);
				image[i][j].rgbtBlue = round(avg);
			}
		}
	}
}


void grayscale_green(int height, int width, RGBTRIPLE** image)
{
	// Loop over each pixel in the image
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			// If the green channel is significantly higher than red and blue
			if (image[i][j].rgbtGreen > image[i][j].rgbtRed + 50 && image[i][j].rgbtGreen > image[i][j].rgbtBlue + 50)
			{
				// Leave the green channel unchanged and set red and blue to 0
				image[i][j].rgbtRed = 0;
				image[i][j].rgbtBlue = 0;
			}
			else
			{
				// Standard grayscale operation
				int total = image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue;
				float avg = total / static_cast<float>(3);
				image[i][j].rgbtRed = round(avg);
				image[i][j].rgbtGreen = round(avg);
				image[i][j].rgbtBlue = round(avg);
			}
		}
	}
}

void grayscale_blue(int height, int width, RGBTRIPLE** image)
{
	// Loop over each pixel in the image
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			// If the blue channel is significantly higher than red and green
			if (image[i][j].rgbtBlue > image[i][j].rgbtRed + 50 && image[i][j].rgbtBlue > image[i][j].rgbtGreen + 50)
			{
				// Leave the blue channel unchanged and set red and green to 0
				image[i][j].rgbtRed = 0;
				image[i][j].rgbtGreen = 0;
			}
			else
			{
				// Standard grayscale operation
				int total = image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue;
				float avg = total / static_cast<float>(3);
				image[i][j].rgbtRed = round(avg);
				image[i][j].rgbtGreen = round(avg);
				image[i][j].rgbtBlue = round(avg);
			}
		}
	}
}


void negative(int heigth, int width, RGBTRIPLE** image)
{
	for (int i = 0; i < heigth; i++)
	{
		for (int j = 0; j < width; j++)
		{
			image[i][j].rgbtRed = 255 - image[i][j].rgbtRed;
			image[i][j].rgbtGreen = 255 - image[i][j].rgbtGreen;
			image[i][j].rgbtBlue = 255 - image[i][j].rgbtBlue;
		}
	}
}

void reflect(int height, int width, RGBTRIPLE** image)
{
	for (int i = 0; i < height; i++)
	{
		int end = width - 1;
		for (int j = 0; j < width/2; j++)
		{
			RGBTRIPLE temp = image[i][j];
			image[i][j] = image[i][end - j];
			image[i][end - j] = temp;
		}
	}
}

void blur(int height, int width, RGBTRIPLE** image)
{
	// Create a copy array
	RGBTRIPLE** copy = create_image(height, width);

	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			copy[i][j] = image[i][j];
		}
	}

	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			int red_total = 0;
			int green_total = 0;
			int blue_total = 0;
			int count = 0;

			// Iterate over the 3x3 grid centered at (i, j)
			for (int di = -1; di <= 1; di++)
			{
				for (int dj = -1; dj <= 1; dj++)
				{
					int ni = i + di;
					int nj = j + dj;

					// Check if (ni, nj) is within the image boundaries
					if (ni >= 0 && ni < height && nj >= 0 && nj < width)
					{
						red_total += copy[ni][nj].rgbtRed;
						green_total += copy[ni][nj].rgbtGreen;
						blue_total += copy[ni][nj].rgbtBlue;
						count++;
					}
				}
			}

			// Calculate the average RGB values
			image[i][j].rgbtRed = round(red_total / static_cast<float>(count));
			image[i][j].rgbtGreen = round(green_total / static_cast<float>(count));
			image[i][j].rgbtBlue = round(blue_total / static_cast<float>(count));
		}
	}

	delete_image(height, copy);
}


// Function to detect edges in an image using the Sobel operator
void edge(int height, int width, RGBTRIPLE** image)
{
    // Create a copy of the original image
    RGBTRIPLE** copy = create_image(height, width);

    // Copy original image to the copy
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            copy[i][j] = image[i][j];
        }
    }

    // Sobel operator matrices for Gx and Gy
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    // Apply Sobel operator
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int Gx_red = 0, Gx_green = 0, Gx_blue = 0;
            int Gy_red = 0, Gy_green = 0, Gy_blue = 0;

            // Loop over 3x3 grid surrounding the pixel
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    int new_i = i + di;
                    int new_j = j + dj;

                    // Check if the neighbor pixel is within bounds
                    if (new_i >= 0 && new_i < height && new_j >= 0 && new_j < width) {
                        RGBTRIPLE pixel = copy[new_i][new_j];

                        // Apply Gx and Gy convolution kernels
                        Gx_red += pixel.rgbtRed * Gx[di + 1][dj + 1];
                        Gx_green += pixel.rgbtGreen * Gx[di + 1][dj + 1];
                        Gx_blue += pixel.rgbtBlue * Gx[di + 1][dj + 1];

                        Gy_red += pixel.rgbtRed * Gy[di + 1][dj + 1];
                        Gy_green += pixel.rgbtGreen * Gy[di + 1][dj + 1];
                        Gy_blue += pixel.rgbtBlue * Gy[di + 1][dj + 1];
                    }
                }
            }

            // Calculate the magnitude of gradients
            int new_red = (int)round(sqrt(Gx_red * Gx_red + Gy_red * Gy_red));
            int new_green = (int)round(sqrt(Gx_green * Gx_green + Gy_green * Gy_green));
            int new_blue = (int)round(sqrt(Gx_blue * Gx_blue + Gy_blue * Gy_blue));

            // Manually cap the values at 255
            if (new_red > 255) {
                new_red = 255;
            }
            if (new_green > 255) {
                new_green = 255;
            }
            if (new_blue > 255) {
                new_blue = 255;
            }

            // Assign capped values back to the image
            image[i][j].rgbtRed = new_red;
            image[i][j].rgbtGreen = new_green;
            image[i][j].rgbtBlue = new_blue;
        }
    }

    // Free the memory used by the copy
    delete_image(height, copy);
}


void draw(int height, int width, RGBTRIPLE** image)
{
    // Create a copy array
    RGBTRIPLE** copy = create_image(height, width);

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Gx convolutional matrix
            int Gx_red = 0;
            int Gx_green = 0;
            int Gx_blue = 0;

            if (i - 1 >= 0) // above
            {
                if (j - 1 >= 0) // top-left
                {
                    Gx_red += -1 * copy[i - 1][j - 1].rgbtRed;
                    Gx_green += -1 * copy[i - 1][j - 1].rgbtGreen;
                    Gx_blue += -1 * copy[i - 1][j - 1].rgbtBlue;
                }

                if (j + 1 < width) // top-right
                {
                    Gx_red += copy[i - 1][j + 1].rgbtRed;
                    Gx_green += copy[i - 1][j + 1].rgbtGreen;
                    Gx_blue += copy[i - 1][j + 1].rgbtBlue;
                }
            }

            if (j - 1 >= 0) // left
            {
                Gx_red += -2 * copy[i][j - 1].rgbtRed;
                Gx_green += -2 * copy[i][j - 1].rgbtGreen;
                Gx_blue += -2 * copy[i][j - 1].rgbtBlue;
            }

            if (j + 1 < width) // right
            {
                Gx_red += 2 * copy[i][j + 1].rgbtRed;
                Gx_green += 2 * copy[i][j + 1].rgbtGreen;
                Gx_blue += 2 * copy[i][j + 1].rgbtBlue;
            }

            if (i + 1 < height) // below
            {
                if (j - 1 >= 0) // bottom-left
                {
                    Gx_red += -1 * copy[i + 1][j - 1].rgbtRed;
                    Gx_green += -1 * copy[i + 1][j - 1].rgbtGreen;
                    Gx_blue += -1 * copy[i + 1][j - 1].rgbtBlue;
                }

                if (j + 1 < width) // bottom-right
                {
                    Gx_red += copy[i + 1][j + 1].rgbtRed;
                    Gx_green += copy[i + 1][j + 1].rgbtGreen;
                    Gx_blue += copy[i + 1][j + 1].rgbtBlue;
                }
            }

            // Gy convolutional matrix
            int Gy_red = 0;
            int Gy_green = 0;
            int Gy_blue = 0;

            if (i - 1 >= 0) // above
            {
                Gy_red += -1 * copy[i - 1][j].rgbtRed;
                Gy_green += -1 * copy[i - 1][j].rgbtGreen;
                Gy_blue += -1 * copy[i - 1][j].rgbtBlue;

                if (j - 1 >= 0) // top-left
                {
                    Gy_red += -1 * copy[i - 1][j - 1].rgbtRed;
                    Gy_green += -1 * copy[i - 1][j - 1].rgbtGreen;
                    Gy_blue += -1 * copy[i - 1][j - 1].rgbtBlue;
                }

                if (j + 1 < width) // top-right
                {
                    Gy_red += -1 * copy[i - 1][j + 1].rgbtRed;
                    Gy_green += -1 * copy[i - 1][j + 1].rgbtGreen;
                    Gy_blue += -1 * copy[i - 1][j + 1].rgbtBlue;
                }
            }

            if (i + 1 < height) // below
            {
                Gy_red += 1 * copy[i + 1][j].rgbtRed;
                Gy_green += 1 * copy[i + 1][j].rgbtGreen;
                Gy_blue += 1 * copy[i + 1][j].rgbtBlue;

                if (j - 1 >= 0) // bottom-left
                {
                    Gy_red += 1 * copy[i + 1][j - 1].rgbtRed;
                    Gy_green += 1 * copy[i + 1][j - 1].rgbtGreen;
                    Gy_blue += 1 * copy[i + 1][j - 1].rgbtBlue;
                }

                if (j + 1 < width) // bottom-right
                {
                    Gy_red += 1 * copy[i + 1][j + 1].rgbtRed;
                    Gy_green += 1 * copy[i + 1][j + 1].rgbtGreen;
                    Gy_blue += 1 * copy[i + 1][j + 1].rgbtBlue;
                }
            }

            // Calculate new values
            float new_red = sqrt(Gx_red * Gx_red + Gy_red * Gy_red);
            float new_green = sqrt(Gx_green * Gx_green + Gy_green * Gy_green);
            float new_blue = sqrt(Gx_blue * Gx_blue + Gy_blue * Gy_blue);

            int magnitude = round((new_red + new_green + new_blue) / 3);

            // Mark edges as black, else white
            if (magnitude > 100)
            {
                image[i][j].rgbtRed = 0;
                image[i][j].rgbtGreen = 0;
                image[i][j].rgbtBlue = 0;
            }
            else
            {
                image[i][j].rgbtRed = 255;
                image[i][j].rgbtGreen = 255;
                image[i][j].rgbtBlue = 255;
            }
        }
    }

    delete_image(height, copy);
}
