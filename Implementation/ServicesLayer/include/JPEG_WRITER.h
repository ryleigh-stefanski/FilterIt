#ifndef JPEG_WRITER_H
#define JPEG_WRITER_H

#include "../interface/IJPEG_Writer.h"
#include "../interface/IImageWriter.h"
#include <string>

/**
 * @brief Implements the `IImageWriter` and `IJPEG_Writer` interfaces.
 *
 * Responsible for opening a JPEG output file, converting a `PPM_Image` object into JPEG format,
 * and writing it to the file.
 */
class JPEG_Writer : public IJPEG_Writer, public IImageWriter {
private:
    int _width; ///< Width of the image.
    int _height; ///< Height of the image.
    IPPM_Image* _buffer; ///< Pointer to the `PPM_Image` buffer.
    unsigned char* _arr; ///< Temporary storage for row data to be passed to the IO proxy.

public:
    JPEG_Writer();

    ~JPEG_Writer();

    /**
     * @brief Saves the given image to a JPEG file.
     *
     * @param outputName The file path for the JPEG output.
     * @param buffer Pointer to the `PPM_Image` object containing the image data.
     */
    void saveImg(std::string outputName, IPPM_Image* buffer);

    /**
     * @brief Retrieves a specific row of pixel data from the image.
     *
     * @param iRow The row index to retrieve.
     * @return A pointer to the pixel data of the specified row.
     */
    unsigned char* getRow(unsigned int iRow);
};

#endif
