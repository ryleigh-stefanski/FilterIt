#include "PPM_Image.h"
#include <iostream>

void applyGrayscaleFilter(PPM_Image& image) {
    // Get image dimensions
    int width = image.getWidth();
    int height = image.getHeight();

    // Iterate through each pixel in the image
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            // Get RGB values of the pixel
            unsigned char r = image.getPixelR(x, y);
            unsigned char g = image.getPixelG(x, y);
            unsigned char b = image.getPixelB(x, y);

            // Calculate the grayscale value (average of RGB)
            unsigned char gray = static_cast<unsigned char>((r + g + b) / 3);

            // Set the pixel to the grayscale value
            image.setPixel(x, y, gray, gray, gray);
        }
    }
}