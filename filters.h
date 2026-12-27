#pragma once

#include "bmp.h"

// below are the function declarations of all the available filters in this app

// grayscale
void grayscale(int height, int width, RGBTRIPLE** image);

// grayscale lumianance
void grayscale_lum(int height, int width, RGBTRIPLE** image);

// sepia
void sepia(int height, int width, RGBTRIPLE** image);

//red tint
void red_tint(int height, int width, RGBTRIPLE** image);

// green tint
void green_tint(int height, int width, RGBTRIPLE** image);

// blue tint
void blue_tint(int height, int width, RGBTRIPLE** image);

// red monochrome
void red_monochrome(int height, int width, RGBTRIPLE** image);

// green monochrome
void green_monochrome(int height, int width, RGBTRIPLE** image);

// blue monochrome
void blue_monochrome(int height, int width, RGBTRIPLE** image);

// grayscale red - this filter will turn every pixel into grayscale, except red ones which pass a certain threshold
void grayscale_red(int height, int width, RGBTRIPLE** image);

// grayscale green - this filter will turn every pixel into grayscale, except green ones which pass a certain threshold
void grayscale_green(int height, int width, RGBTRIPLE** image);

// grayscale blue - this filter will turn every pixel into grayscale, except blue ones which pass a certain threshold
void grayscale_blue(int height, int width, RGBTRIPLE** image);

// negative
void negative(int heigth, int width, RGBTRIPLE** image);

// reflect
void reflect(int height, int width, RGBTRIPLE** image);

// blur
void blur(int height, int width, RGBTRIPLE** image);

// edge
void edge(int height, int width, RGBTRIPLE** image);

// draw
void draw(int height, int width, RGBTRIPLE** image);
