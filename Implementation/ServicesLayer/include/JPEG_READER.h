#ifndef JPEG_READER_H
#define JPEG_READER_H

#include "../interface/IJPEG_Reader.h"
#include "../interface/IImageReader.h"
#include "../interface/IPPM_Image.h"
#include <string>
#include <vector>

/**
 * @brief Implements the `IImageReader` and `IJPEG_Reader` interfaces.
 *
 * Responsible for opening a JPEG input file, reading its data, converting it into PPM format,
 * and creating a `PPM_Image` object.
 */
class JPEG_Reader : public IJPEG_Reader, public IImageReader {
private:
    int _image_height; ///< Height of the image.
    int _image_width;  ///< Width of the image.
    unsigned char* _buffer; ///< Internal buffer for image data.
    IPPM_Image* ppm;        ///< Pointer to the resulting `PPM_Image` object.
    std::vector<unsigned char> _arr; ///< Temporary storage for image pixel data.

    /**
     * @brief Builds a `PPM_Image` object from the image data.
     *
     * @return A pointer to the created `PPM_Image` object.
     */
    IPPM_Image* buildPPM();

    /**
     * @brief Reports errors based on the given code.
     *
     * @param code The error code.
     */
    void reportErrors(int code);

public:
    JPEG_Reader();

    ~JPEG_Reader();

    /**
     * @brief Gets the height of the image.
     *
     * @return The height of the image in pixels.
     */
    int getHeight();

    /**
     * @brief Gets the width of the image.
     *
     * @return The width of the image in pixels.
     */
    int getWidth();

    /**
     * @brief Sets the dimensions of the image.
     *
     * @param height The height of the image in pixels.
     * @param width The width of the image in pixels.
     */
    void setDimensions(int height, int width);

    /**
     * @brief Sets the data for a specific row in the image.
     *
     * @param iRow The row index.
     * @param pRowData Pointer to the row data.
     */
    void setRow(int iRow, unsigned char* pRowData);

    /**
     * @brief Reads an image from a file.
     *
     * @param f The file path of the JPEG image.
     * @return A pointer to the `PPM_Image` object created from the file.
     */
    IPPM_Image* readImage(std::string f);
    unsigned char* getBuffer();
};

#endif
