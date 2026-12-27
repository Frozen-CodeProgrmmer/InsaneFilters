#include "helpers.h"
#include <fstream>
#include <iostream>
#include "create_delete.h"
#include <cstdlib>
#include <cstring>
#include "function_map.h"

int write_bytes_set_filter(int argc, char* argv[])
{
	// return 1 if argc != 4
	if (argc != 4)
	{
		std::cout << "Usage: filename [filter] infile outfile\n";
		return 1;
	}

	const char* filter = argv[1];
	const char* infile_stream = argv[2];
	const char* outfile_stream = argv[3];

	// open infile
	std::fstream infile(infile_stream, std::ios::binary | std::ios::in);
	if (!infile.is_open())
	{
		std::cerr << "Could not open input file\n";
		std::cin.get();
		return 2;
	}

	// open outfile
	std::fstream outfile(outfile_stream, std::ios::binary | std::ios::out);
	if (!outfile.is_open())
	{
		std::cerr << "Could not open output file\n";
		std::cin.get();
		return 3;
	}

	BITMAPFILEHEADER fheader;
	BITMAPINFOHEADER iheader;

	// read header of the infile
	infile.read(reinterpret_cast<char*>(&fheader), sizeof(BITMAPFILEHEADER));
	infile.read(reinterpret_cast<char*>(&iheader), sizeof(BITMAPINFOHEADER));

	// ensure infile is 24 bit uncompressed BMP
	if (fheader.bfType != 0x4d42 || fheader.bfOffBits != 0x36 ||
		iheader.biBitCount != 0x18 || iheader.biCompression != 0)
	{
		infile.close();
		outfile.close();
    	std::cerr << "Incorrect file format\n";
    	std::cerr << "bfType: " << std::hex << fheader.bfType << std::endl;
    	std::cerr << "bfOffBits: " << fheader.bfOffBits << std::endl;
    	std::cerr << "biBitCount: " << iheader.biBitCount << std::endl;
    	std::cerr << "biCompression: " << iheader.biCompression << std::endl;
		std::cin.get();
		return 4;
	}

	// extract image height and width
	LONG height = std::abs(iheader.biHeight);
	LONG width = iheader.biWidth;
	std::cout << "Image height: " << height << ", width: " << width << std::endl;

	// allocate memory for RGBTRIPLE array
	RGBTRIPLE** image = create_image(height, width);
	if (image == nullptr)
	{
		infile.close();
		outfile.close();
		std::cerr << "Could not allocate memory for the image\n";
		std::cin.get();
		return 5;
	}

	// Determine padding for scanlines
	int padding = (4 - (width * sizeof(RGBTRIPLE)) % 4) % 4;

	// Iterate over infile's scanlines
	for (int i = 0; i < height; i++)
	{
		// read row into pixel array
		infile.read(reinterpret_cast<char*>(image[i]), sizeof(RGBTRIPLE) * width);

		// skip over padding
		infile.seekg(padding, std::ios::cur);
	}

	auto it = filters.find(filter);

	if (it != filters.end())
	{
		it->second(height, width, image);
	}
	else
	{
		delete_image(height, image);
		infile.close();
		outfile.close();
		std::cerr << "Input a valid filter\n";
		std::cin.get();
		return 6;
	}

	// write the header info to the outfile
	outfile.write(reinterpret_cast<char*>(&fheader), sizeof(BITMAPFILEHEADER));
	outfile.write(reinterpret_cast<char*>(&iheader), sizeof(BITMAPINFOHEADER));

	for (int i = 0; i < height; i++)
	{
		// write row to outfile
		outfile.write(reinterpret_cast<char*>(image[i]), sizeof(RGBTRIPLE) * width);

		// Write padding at end of row
		for (int k = 0; k < padding; k++)
		{
			outfile.put(0x00);
		}
	}

	delete_image(height, image);
	infile.close();
	outfile.close();
	std::cout << "Filter has been successfully applied\n";
	std::cin.get();

	return 0;
}
