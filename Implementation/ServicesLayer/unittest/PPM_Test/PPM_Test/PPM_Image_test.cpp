#include "pch.h"
#include "PPM_Image_test.h"

PPM_Image image;

void testLoadImage() {
    Message::logMessage(Message::Level::DIAGNOSTIC, 7, "Testing PPM_Image::loadImage...");
    //PPM_Image image;
    image.loadImage("sample.ppm");
    Message::logMessage(Message::Level::DIAGNOSTIC, 10, "PPM_Image::loadImage test completed.");
}

void testSaveImage() {
    Message::logMessage(Message::Level::DIAGNOSTIC, 14, "Testing PPM_Image::saveImage...");
    //PPM_Image image;
    image.saveImage("test.ppm");
    Message::logMessage(Message::Level::DIAGNOSTIC, 17, "PPM_Image::saveImage test completed.");
}

void testApplyFilter() {
    Message::logMessage(Message::Level::DIAGNOSTIC, 21, "Testing PPM_Image::applyFilter...");
    //PPM_Image image;
    image.applyFilter("grayscale");
    Message::logMessage(Message::Level::DIAGNOSTIC, 24, "PPM_Image::applyFilter test completed.");
}

void getWidth()
{
    Message::logMessage(Message::Level::DIAGNOSTIC, 29, "Testing PPM_Image::getWidth...");
    //PPM_Image image;
    Message::logMessage(Message::Level::DIAGNOSTIC, 31, "Width value: " + std::to_string(image.getWidth()));
    Message::logMessage(Message::Level::DIAGNOSTIC, 32, "PPM_Image::getWidth test completed.");
}

void getHeight()
{
    Message::logMessage(Message::Level::DIAGNOSTIC, 37, "Testing PPM_Image::getWidth...");
    //PPM_Image image;
    Message::logMessage(Message::Level::DIAGNOSTIC, 39, "Height value: " + std::to_string(image.getHeight()));
    Message::logMessage(Message::Level::DIAGNOSTIC, 40, "PPM_Image::getWidth test completed.");
}

//void testDisplayImageInfo() {
//    Message::logMessage(Message::Level::DIAGNOSTIC, 40, "Testing PPM_Image::displayImageInfo...");
//    //PPM_Image image;
//    image.displayImageInfo();
//    Message::logMessage(Message::Level::DIAGNOSTIC, 41, "PPM_Image::displayImageInfo test completed.");
//}

void testGetPixel() {
    Message::logMessage(Message::Level::DIAGNOSTIC, 51, "Testing PPM_Image::getPixel methods...");
    //PPM_Image image;

    unsigned char r = image.getPixelR(0, 0);
    unsigned char g = image.getPixelG(0, 0);
    unsigned char b = image.getPixelB(0, 0);

    Message::logMessage(Message::Level::DIAGNOSTIC, 61, "Pixel R value: " + std::to_string(r));
    Message::logMessage(Message::Level::DIAGNOSTIC, 62, "Pixel G value: " + std::to_string(g));
    Message::logMessage(Message::Level::DIAGNOSTIC, 63, "Pixel B value: " + std::to_string(b));

    Message::logMessage(Message::Level::DIAGNOSTIC, 62, "PPM_Image::getPixel methods test completed.");
}

void testSetPixel() {
    Message::logMessage(Message::Level::DIAGNOSTIC, 66, "Testing PPM_Image::setPixel...");
    //PPM_Image image;

    image.setPixel(0, 0, 255, 128, 64); // Set a sample pixel
    Message::logMessage(Message::Level::DIAGNOSTIC, 70, "PPM_Image::setPixel test completed.");
}

void testTracing()
{
    Message::logMessage(Message::Level::DIAGNOSTIC, 75, "Testing PPM_Image::tracing...");
    //PPM_Image image;

    image.tracing("_tracing.ppm"); // Set a sample pixel
    Message::logMessage(Message::Level::DIAGNOSTIC, 79, "PPM_Image::tracing test completed.");
}

void destructor()
{
    Message::logMessage(Message::Level::DIAGNOSTIC, 75, "Testing PPM_Image::destructor...");
    //PPM_Image image;

    image.~PPM_Image();
    Message::logMessage(Message::Level::DIAGNOSTIC, 79, "PPM_Image::destructor test completed.");
}
