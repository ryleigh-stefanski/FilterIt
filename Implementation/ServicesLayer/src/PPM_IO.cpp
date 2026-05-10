#include "../include/PPM_IO.h"
#include <iostream>
#include <fstream>

bool PPM_IO::tracing_enabled = false; // Initialize static member

void PPM_IO::enableTracing(bool enable) {
    tracing_enabled = enable;
}

void PPM_IO::trace(const PPM_Image& image, const std::string& filePath) {
    if (!tracing_enabled) {
        return; // Exit if tracing is disabled
    }

    std::ofstream outputFile(filePath);
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open trace file: " << filePath << std::endl;
        return;
    }

    // Write image data to file in PPM format
    outputFile << image.getFormat() << "\n"
        << image.getWidth() << " " << image.getHeight() << "\n"
        << image.getMaxColorValue() << "\n";

    const int width = image.getWidth();
    const int height = image.getHeight();

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            outputFile << static_cast<int>(image.getPixelR(x, y)) << " "
                << static_cast<int>(image.getPixelG(x, y)) << " "
                << static_cast<int>(image.getPixelB(x, y)) << " ";
        }
        outputFile << "\n";
    }

    outputFile.close();
}
