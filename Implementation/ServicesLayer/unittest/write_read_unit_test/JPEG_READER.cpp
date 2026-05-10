#include "JPEG_READER.h"
#include "JPEG_WRITER.h"
#include "JPEG_IO_Proxy.h"
#include <iostream>

JPEG_Reader::JPEG_Reader()
{
	_image_height = 0;
	_image_width = 0;
	_buffer = 0;
	ppm = new IPPM_Image();
}

JPEG_Reader::~JPEG_Reader()
{
	delete _buffer;
}

//this goes in driver
IPPM_Image* JPEG_Reader::buildPPM(std::string input)
{
	auto* firstElement = this->readImage(input);
	auto* ptr = &_arr[0];
	ppm->ppm.resize(_image_width * _image_height * 3, 0);
	int pixel = 0;
	for(int i = 0; i < _arr.size() / 3; i++){
		//std::cout << "Pixel#: " << pixel++ << " R: " << (unsigned int)(*ptr)
		//	<< "G: " << (unsigned int)(*(ptr + 1))
		//	<< "B: " << (unsigned int)(*(ptr + 2))
		//	<< std::endl;
		ppm->ppm.at(i * 3 + 0) = (unsigned int)(*ptr);
		ppm->ppm.at(i * 3 + 1) = (unsigned int)(*(ptr + 1));
		ppm->ppm.at(i * 3 + 1) = (unsigned int)(*(ptr + 2));
		ptr += 3;
		}
	return ppm;
}

unsigned char* JPEG_Reader::readImage(std::string f)
{
		int retcode = JPEG_IO_Proxy::Read_JPEG(this, f);
		if (retcode == 0) {
			std::cout << "Error reading file..." << std::endl;
			return nullptr;
		}
		return &(_arr[0]);
}

int JPEG_Reader::getHeight()
{
	return _image_height;
}

int JPEG_Reader::getWidth()
{
	return _image_width;
}

void JPEG_Reader::setDimensions(int height, int width)
{
	_image_height = height;
	_image_width = width;
	_arr.resize(_image_width * _image_height * 3, 0);	//times 3 since rgb
	_buffer = &(_arr[0]);
}

void JPEG_Reader::setRow(int iRow, unsigned char* pRowData)
{
	//Error handling for empty vector
	if (_arr.size() == 0)
	{
		reportErrors(0);
		return;			
	}

	//Error handling for out of bounds
	if (iRow < 0 || iRow >= _image_height) {
		reportErrors(1);
		return;
	}

	auto* inputPtr = pRowData;
	auto* outputPtr = &_arr[0] + (iRow * _image_width * 3);
	
	// Loop through the width of the image
	for (int i = 0; i < _image_width * 3; i++) {
		*outputPtr = *inputPtr;
		++outputPtr;
		++inputPtr;
	}
}

//0 = set row error has occured due to empty vector
//1 = set row error has occured due to row index being out of bounds
void JPEG_Reader::reportErrors(int code)
{
	switch (code) {
	case 0:
		std::cerr << "setRow_Error: Empty vector." << std::endl;
		break;
	case 1:
		std::cerr << "setRow_Error: Row index is out of bounds " << std::endl;
		break;
	}
	
}
