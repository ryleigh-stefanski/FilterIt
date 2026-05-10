#ifndef PPM_IMAGE_H
#define PPM_IMAGE_H

#include "../interface/IPPM_Image.h"
#include <string>

class PPM_Image : public IPPM_Image {
private:
    int width;
    int height;
    int maxColorValue;
    unsigned char* pixelData; // Pointer for image data (dynamic memory)
    std::string format; // Format of the PPM file (e.g., P3)

    // Private helper functions
    void clearImage(); // Clears the image data

public:
    // Inner class to represent RGB color values for each pixel
    class RGB {
    public:
        unsigned char r, g, b;
        RGB() : r(0), g(0), b(0) {}
        RGB(unsigned char r, unsigned char g, unsigned char b) : r(r), g(g), b(b) {}
    };

    // Constructor and destructor
    PPM_Image();
    ~PPM_Image();

    // Implementing methods from IPPM_Image interface
    void loadImage(const std::string& filePath) override; // Loads a PPM file
    void saveImage(const std::string& filePath) const override; // Saves a PPM file
    void applyFilter(const std::string& filterName) override; // Applies a filter (not implemented yet)
    void build_PPM(unsigned char* data, unsigned int width, unsigned int height) override;

    // Accessor methods
    int getWidth() const;
    int getHeight() const;
    int getMaxColorValue() const;
    string getFormat() const;

    // Setter methods
    void setWidth(int Width);
    void  setHeight(int Hieght);
    void  setMaxColorValue(int maxColorValue);
    void  setFormat(string format);

    // Pixel-level access functions for individual color channels
    unsigned char getPixelR(short x, short y) const override;
    unsigned char getPixelG(short x, short y) const override;
    unsigned char getPixelB(short x, short y) const override;
    void setPixel(short x, short y, unsigned char r, unsigned char g, unsigned char b) override;

    // Tracing functionality
    void tracing(const std::string& filePath);
};

#endif // PPM_IMAGE_H
