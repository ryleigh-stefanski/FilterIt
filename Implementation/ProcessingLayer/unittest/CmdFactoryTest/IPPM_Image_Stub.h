#ifndef IPPM_IMAGE_STUB_H
#define IPPM_IMAGE_STUB_H

#include "IPPM_Image.h"

class IPPM_Image_Stub : public IPPM_Image {
public:
    IPPM_Image_Stub();
    void loadImage(const string& filePath);
    void saveImage(const string& filePath);
    void applyFilter(const string& filterName);
    void displayImageInfo() const;
    ~IPPM_Image_Stub();
};

#endif // !IPPM_IMAGE_STUB_H
