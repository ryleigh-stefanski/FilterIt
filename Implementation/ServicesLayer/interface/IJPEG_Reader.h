#ifndef IJPEG_READER_H
#define IJPEG_READER_H

#include <string>
class IPPM_Image;

class IJPEG_Reader
{
  public:
	// JPEG_Reader must implement this interface. 
	// JPEG_Reader calls JPEG_IO_Proxy::Read_JPEG() to read and convert an image, and
	// these methods are "callbacks", called by JPEG_IO_Proxy's methods of the similar names.
	// Use the arguments to set attributes for JPEG_Reader (and/or its PPM_Image).
	//virtual IPPM_Image* buildPPM(std::string input) = 0;

	virtual IPPM_Image* readImage(std::string f) = 0;
	virtual unsigned char* getBuffer() = 0;

	virtual void setDimensions(int height, int width)=0;
	// height is the number of rows, width is the number of columns

	virtual void setRow(int iRow,unsigned char* pRowData)=0;
	// iRow is the row number (starting with 0)
	// pRowData points to the pixel data for that row (width*3 unsigned chars)

	virtual int getHeight() = 0;
	virtual int getWidth() = 0;

	virtual ~IJPEG_Reader() {};
};

#endif 
