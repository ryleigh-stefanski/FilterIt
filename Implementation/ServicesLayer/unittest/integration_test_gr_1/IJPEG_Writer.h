#ifndef IJPEG_WRITER_H
#define IJPEG_WRITER_H

#include <string>
class IPPM_Image;
class IImageWriter;

class IJPEG_Writer
{
  public:
	// JPEG_Writer must implement this interface. 
	// JPEG_Writer calls JPEG_IO_Proxy::Write_JPEG() to convert and write an image, and
	// this method is a "callback", called by JPEG_IO_Proxy's methods of a similar name.
	 // virtual void saveImg(unsigned int height, unsigned int width, std::string outputName, unsigned char* buffer) = 0;
	  virtual void saveImg(std::string outputName, IPPM_Image* buffer) = 0;
	  virtual unsigned char* getRow(unsigned int iRow) =0;
	  // Return a pointer to the image data in row iRow, where
	  // 0 <= iRow < image height.

	virtual ~IJPEG_Writer() {};
};

#endif 
