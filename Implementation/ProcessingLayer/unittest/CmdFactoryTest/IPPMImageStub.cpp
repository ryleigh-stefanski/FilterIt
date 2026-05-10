#include "IPPM_Image_Stub.h"
#include <iostream>

IPPM_Image_Stub::IPPM_Image_Stub() {

}

void IPPM_Image_Stub::loadImage(const string& filePath) {
	std::cout << "Image Loaded" << std::endl;
}
void IPPM_Image_Stub::saveImage(const string& filePath) {
	std::cout << "Image Saved" << std::endl;

}
void IPPM_Image_Stub::applyFilter(const string& filterName) {
	std::cout << "Filter Applied" << std::endl;

}
void IPPM_Image_Stub::displayImageInfo() const {
	std::cout << "Image Info Displayed" << std::endl;

}

IPPM_Image_Stub::~IPPM_Image_Stub() {

}