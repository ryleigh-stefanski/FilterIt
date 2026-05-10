#ifndef JPEG_READER_H
#define JPEG_READER_H

#include "IJPEG_Reader.h"
#include "IImageReader.h"

#include <string>
#include <vector>

//implements IImageReader and IJPEG_Reader

//could be put in stub
struct IPPM_Image {
	std::vector<unsigned int> ppm;
};

class JPEG_Reader : public IJPEG_Reader, public IImageReader{
private:
	int _image_height;
	int _image_width;
	unsigned char* _buffer;
	IPPM_Image* ppm;			//for return ppm
	std::vector<unsigned char> _arr;
	void reportErrors(int code);
public:
	JPEG_Reader();
	~JPEG_Reader();

	int getHeight();
	int getWidth();

	IPPM_Image* buildPPM(std::string input);
	void setDimensions(int height, int width);
	void setRow(int iRow, unsigned char* pRowData);

	unsigned char* readImage(std:: string f);
};

#endif