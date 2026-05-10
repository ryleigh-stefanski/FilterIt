#include "../include/JPEG_Writer.h"
#include "./../include/JPEG_IO_Proxy.h"
#include "./../include/PPM_Image.h"
#include <stdlib.h>
#include <iostream>

JPEG_Writer::JPEG_Writer()
{
	_buffer = nullptr;
	_height = 0;
	_width = 0;
}

JPEG_Writer::~JPEG_Writer()
{
	delete _buffer;
	delete _arr;
}

void JPEG_Writer::saveImg(std::string outputName, IPPM_Image* buffer)
{
	_height = buffer->getHeight();
	_width = buffer->getWidth();
	_buffer = buffer;
	_arr = (unsigned char*)calloc(_height * _width * 3, sizeof( unsigned char));
	unsigned int pixel = 0;
	for (int i = 0; i < _height; i++) {
		for (int j = 0; j < _width; j++) {
			_arr[pixel++] = buffer->getPixelR(j, i);
			_arr[pixel++] = buffer->getPixelG(j, i);
			_arr[pixel++] = buffer->getPixelB(j, i);
		}
	}
	JPEG_IO_Proxy::Write_JPEG(this, _height, _width, outputName);		//this should do it?
}

unsigned char* JPEG_Writer::getRow(unsigned int iRow)
{
	if (iRow > _width) {
		std::cout << "iRow is out of range" << std::endl;
		return nullptr;
	}
	auto* outputPtr = _arr + (iRow * _width * 3);		//this is basically from jpeg_readers setrow
	return outputPtr;
}
