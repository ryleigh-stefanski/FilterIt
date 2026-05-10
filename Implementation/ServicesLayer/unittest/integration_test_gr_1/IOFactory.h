#ifndef IOFACTORY_H
#define IOFACTORY_H

#include "IIOFactory.h"

/**
 * @file IOFactory.h
 * @brief Implementation of the IIOFactory interface.
 *
 * IOFactory is a class factory (V3) that creates JPEG_Reader and JPEG_Writer objects,
 * returning them as IImageReader* and IImageWriter* respectively.
 */
class IOFactory : public IIOFactory {
public:
    /**
     * @brief Creates an image reader for JPEG files.
     * @return A pointer to a JPEG_Reader object as an IImageReader.
     */
    IImageReader* createJPEGReader() override;

    /**
     * @brief Creates an image writer for JPEG files.
     * @return A pointer to a JPEG_Writer object as an IImageWriter.
     */
    IImageWriter* createJPEGWriter() override;

    ~IOFactory() override = default;
};

#endif // IOFACTORY_H
