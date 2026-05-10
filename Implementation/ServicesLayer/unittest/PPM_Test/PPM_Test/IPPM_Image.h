#ifndef IPPM_IMAGE_H
#define IPPM_IMAGE_H
#include <string>

using namespace std;

class IPPM_Image {
public:
    virtual ~IPPM_Image() {}

    // Pure virtual functions (to be defined in PPM_Image)
    virtual void loadImage(const string& filePath) = 0;
    virtual void saveImage(const string& filePath) const = 0;  // Add const qualifier here
    virtual void applyFilter(const string& filterName) = 0;
    virtual void clearImage() = 0;
    //virtual void displayImageInfo() const = 0;

    // Pixel-level access functions
    virtual unsigned char getPixelR(short x, short y) const = 0;
    virtual unsigned char getPixelG(short x, short y) const = 0;
    virtual unsigned char getPixelB(short x, short y) const = 0;
    virtual void setPixel(short x, short y, unsigned char r, unsigned char g, unsigned char b) = 0;
};

#endif // IPPM_IMAGE_H
