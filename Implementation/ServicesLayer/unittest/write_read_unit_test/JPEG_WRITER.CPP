#include "JPEG_WRITER.h"
#include "JPEG_IO_Proxy.h"
#include <iostream>

//do something with me later please

//so this is basically going to be very similar to image reader


// we are going to use WriteJPEG (GETROWFUNC GetRow, int image_height, int image_width, const char* outputFileName)

//we  need to write get row

JPEG_WRITER::JPEG_WRITER()
{
	_buffer = nullptr;
	_height = 0;
	_width = 0;
}

JPEG_WRITER::~JPEG_WRITER()
{
	delete _buffer;
}

void JPEG_WRITER::saveImg(unsigned int height, unsigned int width, std::string outputName, unsigned char* buffer)
{
	_height = height;		//we need width, do we need height?
	_width = width;
	_buffer = buffer;
	JPEG_IO_Proxy::Write_JPEG(this, _height, _width, outputName);		//this should do it?
}

unsigned char* JPEG_WRITER::getRow(unsigned int iRow)
{
	if (iRow > _width) {
		std::cout << "iRow is out of range" << std::endl;
		return nullptr;
	}
	auto* outputPtr = _buffer + (iRow * _width * 3);		//this is basically from jpeg_readers setrow
	return outputPtr;
}
