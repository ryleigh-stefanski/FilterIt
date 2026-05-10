#include "IPPM_Image_Stub.h"
#include <iostream>

IPPM_Image_Stub::IPPM_Image_Stub() {

}

void IPPM_Image_Stub::loadImage(const string& filePath) {

};

void IPPM_Image_Stub::saveImage(const string& filePath) const {

};

void IPPM_Image_Stub::applyFilter(const string& filterName) {

};

void IPPM_Image_Stub::clearImage() {

};

// Pixel-level access functions
unsigned char IPPM_Image_Stub::getPixelR(short x, short y) const {
	return 'A';
};

unsigned char IPPM_Image_Stub::getPixelG(short x, short y) const {
	return 'B';
};

unsigned char IPPM_Image_Stub::getPixelB(short x, short y) const {
	return 'C';
};

void IPPM_Image_Stub::setPixel(short x, short y, unsigned char r, unsigned char g, unsigned char b) {

};

IPPM_Image_Stub::~IPPM_Image_Stub() {

}