#ifndef JPEG_WRITER_H
#define JPEG_WRITER_H

#include "IJPEG_Writer.h"
#include <string>

class JPEG_WRITER : public IJPEG_Writer {
private:
	int _width;
	int _height;
	unsigned char* _buffer;
public:
	JPEG_WRITER();
	~JPEG_WRITER();

	void saveImg(unsigned int height, unsigned int width, std::string outputName, unsigned char* buffer);
	unsigned char* getRow(unsigned int iRow);
};

#endif