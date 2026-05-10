#include "../include/PPM_Image.h"
#include "../include/PPM_IO.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

PPM_Image::PPM_Image() :
    width(0),
    height(0),
    maxColorValue(0),
    pixelData(nullptr),
    format("P3") {
}

PPM_Image::~PPM_Image() {
    clearImage(); // Free allocated memory
}

void PPM_Image::loadImage(const string& filePath) {
    ifstream inputFile(filePath);
    if (!inputFile.is_open()) {
        cerr << "Failed to open file: " << filePath << endl;
        return;
    }

    inputFile >> format;  // Read the PPM format (P3)
    inputFile >> width >> height >> maxColorValue;

    // Skip the remaining newline character after max color value
    inputFile.ignore();

    // Allocate memory for pixel data
    try {
        pixelData = new unsigned char[width * height * 3];
    }
    catch (const bad_alloc&) {
        cerr << "Memory allocation failed for image data." << endl;
        return;
    }

    if (format == "P3") {
        // Read pixel data as ASCII integers
        for (int i = 0; i < width * height * 3; ++i) {
            int colorValue;
            inputFile >> colorValue;
            pixelData[i] = static_cast<unsigned char>(colorValue);
        }
    }
    else {
        cerr << "Unsupported format. Only ASCII P3 is supported." << endl;
    }

    inputFile.close();
}

void PPM_Image::saveImage(const string& filePath) const {
    if (!pixelData) {
        cerr << "No image data to save." << endl;
        return;
    }

    ofstream outputFile(filePath);
    if (!outputFile.is_open()) {
        cerr << "Failed to save file: " << filePath << endl;
        return;
    }

    outputFile << format << "\n" << width << " " << height << "\n" << maxColorValue << "\n";
    for (int i = 0; i < width * height * 3; ++i) {
        outputFile << static_cast<int>(pixelData[i]) << " ";
        if ((i + 1) % (width * 3) == 0) {
            outputFile << "\n";
        }
    }

    outputFile.close();
}

void PPM_Image::setPixel(short x, short y, unsigned char r, unsigned char g, unsigned char b) {
    if (!pixelData || x < 0 || x >= width || y < 0 || y >= height) {
        cerr << "Invalid pixel coordinates or uninitialized data." << endl;
        return;
    }

    int index = (y * width + x) * 3;
    pixelData[index] = r;
    pixelData[index + 1] = g;
    pixelData[index + 2] = b;
}

unsigned char PPM_Image::getPixelR(short x, short y) const {
    if (!pixelData || x < 0 || x >= width || y < 0 || y >= height) {
        cerr << "Invalid pixel coordinates or uninitialized data." << endl;
        return 0;
    }

    return pixelData[(y * width + x) * 3];
}

unsigned char PPM_Image::getPixelG(short x, short y) const {
    if (!pixelData || x < 0 || x >= width || y < 0 || y >= height) {
        cerr << "Invalid pixel coordinates or uninitialized data." << endl;
        return 0;
    }

    return pixelData[(y * width + x) * 3 + 1];
}

unsigned char PPM_Image::getPixelB(short x, short y) const {
    if (!pixelData || x < 0 || x >= width || y < 0 || y >= height) {
        cerr << "Invalid pixel coordinates or uninitialized data." << endl;
        return 0;
    }

    return pixelData[(y * width + x) * 3 + 2];
}

void PPM_Image::applyFilter(const string& filterName) {
    cout << "applyFilter is currently not implemented for any filters." << endl;
}

void PPM_Image::clearImage() {
    if (pixelData) {
        delete[] pixelData;
        pixelData = nullptr;
    }
    width = 0;
    height = 0;
    maxColorValue = 0;
    format = "P3";
}

void PPM_Image::tracing(const std::string& filePath) {
    if (!pixelData) {
        cerr << "No image data to trace." << endl;
        return;
    }

    PPM_IO::trace(*this, filePath); // Use PPM_IO for tracing
}

int PPM_Image::getWidth() const {
    return width;
}

int PPM_Image::getHeight() const {
    return height;
}

int PPM_Image::getMaxColorValue() const
{
    return maxColorValue;
}

string PPM_Image::getFormat() const
{
    return format;
}

void PPM_Image::setWidth(int Width)
{
    this->width = Width;
}

void PPM_Image::setHeight(int Height)
{
    this->height = Height;
}

void PPM_Image::setMaxColorValue(int maxColorValue)
{
    this->maxColorValue = maxColorValue;
}

void PPM_Image::setFormat(string format)
{
    this->format = format;
}

void PPM_Image::build_PPM(unsigned char* data, unsigned int width, unsigned int height)
{
    // Set the image dimensions
    this->width = width;
    this->height = height;
    this->maxColorValue = 255; // Default max color value for PPM

    // Allocate memory for pixel data
    try {
        pixelData = new unsigned char[width * height * 3];
    }
    catch (const std::bad_alloc&) {
        std::cerr << "Memory allocation failed for image data." << std::endl;
        return;
    }

    // Copy the pixel data from the input array
    std::copy(data, data + (width * height * 3), pixelData);

    // Set the format to P3 (ASCII PPM)
    format = "P3";

}
