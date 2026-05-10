#include "JPEG_READER.h"
#include "JPEG_WRITER.h"
#include "IOFactory.h"
#include "PPM_Image.h"
#include "Message.h"
#include <iostream>

int main()
{
	IIOFactory* factory = nullptr;
	IImageReader* reader = nullptr;
	IImageWriter* writer = nullptr;
	IPPM_Image* ppm = nullptr;
	std::string saveName = "saved.jpg";

	try {
		factory = new IOFactory();
		Message::logMessage(Message::Level::DIAGNOSTIC, 01, "IOFactory has been succesfully created");
	}
	catch (...) {
		Message::logMessage(Message::Level::ERROR, 02, "IOFactory has not been succesfully created");

	}

	try {
		reader = factory->createJPEGReader();
		Message::logMessage(Message::Level::DIAGNOSTIC, 11, "JPEGReader has been succesfully created");
	}
	catch (...) {
		Message::logMessage(Message::Level::ERROR, 12, "JPEGReader has not been succesfully created");
	}
	
	try {
		writer = factory->createJPEGWriter();
		Message::logMessage(Message::Level::DIAGNOSTIC, 21, "JPEGWriter has been succesfully created");
	}
	catch (...) {
		Message::logMessage(Message::Level::ERROR, 22, "JPEGWriter has not been succesfully created");
	}

	try {
		ppm = reader->readImage("testimg1.jpg");
		Message::logMessage(Message::Level::DIAGNOSTIC, 31, "PPM has been succesfully created from img");
	}
	catch (...) {
		Message::logMessage(Message::Level::ERROR, 32, "PPM has not been succesfully created from img");
	}

	try {
		writer->saveImg(saveName, ppm);
		Message::logMessage(Message::Level::DIAGNOSTIC, 41, "Image has been succesffully saved from PPM");
	}
	catch (...) {
		Message::logMessage(Message::Level::ERROR, 42, "Image has not been succesffully saved from PPM");
	}

	Message::logMessage(Message::Level::DIAGNOSTIC, 99, "Program Execution has been halted");
	return 0;
}
