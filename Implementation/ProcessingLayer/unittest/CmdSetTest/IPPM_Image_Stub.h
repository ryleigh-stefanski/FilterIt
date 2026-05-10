#ifndef IPPM_IMAGE_STUB_H
#define IPPM_IMAGE_STUB_H

#include "IPPM_Image.h"

class IPPM_Image_Stub : public IPPM_Image {
public:
    IPPM_Image_Stub();

    void loadImage(const string& filePath);
    void saveImage(const string& filePath) const;  // Add const qualifier here
    void applyFilter(const string& filterName);
    void clearImage();
    //virtual void displayImageInfo() const = 0;

    // Pixel-level access functions
    unsigned char getPixelR(short x, short y) const;
    unsigned char getPixelG(short x, short y) const;
    unsigned char getPixelB(short x, short y) const;
    void setPixel(short x, short y, unsigned char r, unsigned char g, unsigned char b);

    ~IPPM_Image_Stub();
};

#endif // !IPPM_IMAGE_STUB_H
