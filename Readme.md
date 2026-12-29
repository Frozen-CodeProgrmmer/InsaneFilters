# Insane Filters

## C++ CLI BMP Filter Tool

Insane Filters is CLI tool that applies a user-selected filter to a BMP image.

### Build Instructions

Simply type `make` in the terminal. The complier specified in `Makefile` is clang++ and the target is C++17.

### Filter Options

There are a total of 17 filters available:
- `grayscale` applies a grayscale filter
- `grayscale_lum` takes into account the perceived luminance of colours by the human eye
- `sepia` applies a sepia filter
- `red_tint` applies a red tint on the image
- `green_tint` applies a green tint on the image
- `blue_tint` applies a blue tint on the image
- `red_monochrome` applies a red mono-chromatic filter on the image
- `green_monochrome` applies a green mono-chromatic filter on the image
- `blue_monochrome` applies a blue mono-chromatic filter on the image
- `grayscale_red` turns the whole image grayscale except for items that were originally red
- `grayscale_green` turns the whole image grayscale except for items that were originally green
- `grayscale_blue` turns the whole image grayscale except for items that were originally blue
- `negative` applies a negative filter
- `reflect` flips the image horizontally
- `blur` applies a blur effect
- `edge` creates contrast between edges and non-edges in the image
- `draw` makes the image look like a sketch

### Running Instructions

__Usage__: ./InsaneFilters \[Filter\] \[InputFile\] \[OutputFile\]

Here's and example with the `red_monochrome` filter:

![alt text](image.png)

__End Result:__

![alt text](image-1.png)

You can find sample images in `images/`. The 2 `.png` files in the directory are the ones used in this README, they are not sample images (obv, this is a an app for `.bmp` files).
