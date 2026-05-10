#ifndef IIMAGEWRITER_H
#define IIMAGEWRITER_H

#include <string>
class IPPM_Image;

/**
 * @brief Interface for image writers, such as JPEG_Writer and others in the future.
 */
class IImageWriter
{
public:
    IImageWriter() {};

    virtual ~IImageWriter() {};

    /**
     * @brief Saves an image to the specified file.
     *
     * @param outputName The file path to save the image to.
     * @param buffer A pointer to the IPPM_Image object containing the image data to save.
     */
    virtual void saveImg(std::string outputName, IPPM_Image* buffer) = 0;
};

#endif

