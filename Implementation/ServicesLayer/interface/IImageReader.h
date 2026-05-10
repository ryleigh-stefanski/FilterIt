#ifndef IIMAGEREADER_H
#define IIMAGEREADER_H

#include <string>
class IPPM_Image;

/**
 * @brief Interface for image readers, such as JPEG_Reader and others in the future.
 */
class IImageReader
{
public:
    IImageReader() {};

    virtual ~IImageReader() {};

    /**
     * @brief Reads an image from the specified file.
     *
     * @param f The file path to read the image from.
     * @return A pointer to the IPPM_Image object representing the read image.
     */
    virtual IPPM_Image* readImage(std::string f) = 0;
    virtual unsigned char* getBuffer() = 0;
};

#endif
