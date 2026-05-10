#include "Frame.h"
#include "Param.h"
#include "Message.h"
#include "IPPM_Image.h"
#include <string>

#define DEFAULT_THICKNESS "5"
#define DEFAULT_COLOR "000000"

Frame::Frame(void) {
	_thickness = new Param("thickness", DEFAULT_THICKNESS);
	_color = new Param("color", DEFAULT_COLOR);
}

void Frame::setParameter(Param* param) {
	std::string paramName = "";
	for (char i : param->getName()) {
		paramName += std::tolower(i);
	}
	if (paramName == "thickness") {
		_thickness = param;
	}
	else if (paramName == "color") {
		try {
			std::stoul(param->getValue(), 0, 16);
			_color = param;
		}
		catch (const std::invalid_argument& e)
		{
			Message::logMessage(Message::Level::ERROR, 1, "Error, Filter Parameter [Color] must be a hex color code, " + param->getValue() + " is invalid");
		}
	}
	else {
		Message::logMessage(Message::Level::ERROR, 1, "Parameter " + paramName + " is not valid for Filter {Frame}");
	}
}

void Frame::apply(IPPM_Image* image) {
	int imageHeight = image->getHeight();
	int imageWidth = image->getWidth();
	int borderThickness = _thickness->toInt();
	try {
		unsigned char r = hexToChar(_color->getValue().substr(0, 2));
		unsigned char g = hexToChar(_color->getValue().substr(2, 2));
		unsigned char b = hexToChar(_color->getValue().substr(4, 2));

		// Top and Bottom Loop
		for (int y = 0; y < borderThickness; y++) {
			for (int x = 0; x < imageWidth; x++) {
				image->setPixel(x, y, r, g, b);
				image->setPixel(x, imageHeight - (y+1), r, g, b);
			}
		}

		// Sides Loop
		for (int x = 0; x < borderThickness; x++) {
			for (int y = borderThickness; y < imageHeight - borderThickness; y++) {
				image->setPixel(x, y, r, g, b);
				image->setPixel(imageWidth - (x+1), y, r, g, b);
			}
		}
	}
	catch (const std::invalid_argument& e) {
		Message::logMessage(Message::Level::ERROR, 2, "Error Occured when applying filter [Frame]: Invalid Color String, Application Canceled");
		return;
	}
}

void Frame::revert() {
	_thickness->setValue(DEFAULT_THICKNESS);
	_color->setValue(DEFAULT_COLOR);
}

Frame::~Frame() {
	// Making sure created Param objects are deleted
	delete _thickness;
	delete _color;
}

unsigned char Frame::hexToChar(std::string hex) {
	
	try {
		unsigned long value = std::stoul(hex, 0, 16);
		unsigned char out = static_cast<unsigned char>(value);
		return out;
	}
	catch (const std::invalid_argument& e) {
		Message::logMessage(Message::Level::ERROR, 2, hex + " is not a valid hex string");
		throw;
	}
}

// No instance exists at program start

IFilter* Frame::_instance = 0;

IFilter* Frame::Instance() {
	if (_instance == 0) {
		_instance = new Frame();
	}
	return _instance;
}

IFilter* NewFrame() {
	return Frame::Instance();
}