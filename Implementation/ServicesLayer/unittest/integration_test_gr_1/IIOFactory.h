#ifndef IIOFACTORY_H
#define IIOFACTORY_H

class IImageReader;
class IImageWriter;

/**
 * @file IIOFactory.h
 * @brief Interface for IOFactory.
 *
 * This interface defines the factory methods for creating image readers and writers.
 * Implements the V4 factory method pattern.
 */
class IIOFactory {
public:
    /**
     * @brief Static method to create an IOFactory instance.
     * @return A pointer to a newly created IOFactory instance.
     */
    static IIOFactory* newIOFactory();

    /**
     * @brief Creates an image reader for JPEG files.
     * @return A pointer to an IImageReader for reading JPEG files.
     */
    virtual IImageReader* createJPEGReader() = 0;

    /**
     * @brief Creates an image writer for JPEG files.
     * @return A pointer to an IImageWriter for writing JPEG files.
     */
    virtual IImageWriter* createJPEGWriter() = 0;

    virtual ~IIOFactory() {}
};

#endif // IIOFACTORY_H
