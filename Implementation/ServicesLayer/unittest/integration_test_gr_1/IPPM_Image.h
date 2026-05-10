#ifndef IPPM_IMAGE_H
#define IPPM_IMAGE_H

#include <string>

using namespace std;

/**
 * @brief Interface for PPM_Image.
 *
 * Defines the essential operations for managing and manipulating PPM images.
 */
class IPPM_Image {
public:
    virtual ~IPPM_Image() {}

    /**
     * @brief Loads an image from the specified file.
     *
     * @param filePath The file path to load the image from.
     */
    virtual void loadImage(const string& filePath) = 0;

    virtual void build_PPM(unsigned char* data, unsigned int width, unsigned int height) = 0;

    /**
     * @brief Saves the current image to the specified file.
     *
     * @param filePath The file path to save the image to.
     */
    virtual void saveImage(const string& filePath) const = 0;

    /**
     * @brief Applies a specified filter to the image.
     *
     * @param filterName The name of the filter to apply.
     */
    virtual void applyFilter(const string& filterName) = 0;

    /**
     * @brief Clears the image, resetting it to a default or empty state.
     */
    virtual void clearImage() = 0;

    /**
     * @brief Gets the red component of a pixel at the specified coordinates.
     *
     * @param x The x-coordinate of the pixel.
     * @param y The y-coordinate of the pixel.
     * @return The red component value (0-255).
     */
    virtual unsigned char getPixelR(short x, short y) const = 0;

    /**
     * @brief Gets the green component of a pixel at the specified coordinates.
     *
     * @param x The x-coordinate of the pixel.
     * @param y The y-coordinate of the pixel.
     * @return The green component value (0-255).
     */
    virtual unsigned char getPixelG(short x, short y) const = 0;

    /**
     * @brief Gets the blue component of a pixel at the specified coordinates.
     *
     * @param x The x-coordinate of the pixel.
     * @param y The y-coordinate of the pixel.
     * @return The blue component value (0-255).
     */
    virtual unsigned char getPixelB(short x, short y) const = 0;

    /**
     * @brief Sets the RGB values of a pixel at the specified coordinates.
     *
     * @param x The x-coordinate of the pixel.
     * @param y The y-coordinate of the pixel.
     * @param r The red component value (0-255).
     * @param g The green component value (0-255).
     * @param b The blue component value (0-255).
     */
    virtual void setPixel(short x, short y, unsigned char r, unsigned char g, unsigned char b) = 0;

    // Accessor methods
    virtual int getWidth() const = 0;
    virtual int getHeight() const = 0;
    virtual int getMaxColorValue() const = 0;
    virtual string getFormat() const = 0;

    // Setter methods
    virtual void setWidth(int Width) = 0;
    virtual void  setHeight(int Hieght) = 0;
    virtual void  setMaxColorValue(int maxColorValue) = 0;
    virtual void  setFormat(string format) = 0;

    // Tracing functionality
    virtual void tracing(const std::string& filePath) = 0;
};

#endif // IPPM_IMAGE_H
