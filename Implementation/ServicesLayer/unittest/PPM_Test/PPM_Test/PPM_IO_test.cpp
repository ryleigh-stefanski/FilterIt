#include "PPM_IO_test.h"
#include "../../../include/PPM_Image.h"

void testEnableTracing()
{
    Message::logMessage(Message::Level::DIAGNOSTIC, 6, "Testing PPM_IO::testEnableTracing...");
    PPM_IO::enableTracing(true);
    Message::logMessage(Message::Level::DIAGNOSTIC, 8, "PPM_IO::testEnableTracing test completed.");
}

void testTrace()
{
    Message::logMessage(Message::Level::DIAGNOSTIC, 13, "Testing PPM_IO::testTrace...");
    PPM_Image image;
    image.loadImage("sample.ppm");
    PPM_IO::trace(image, "_tracing2.ppm");
    image.~PPM_Image();
    Message::logMessage(Message::Level::DIAGNOSTIC, 16, "PPM_IO::testTrace test completed.");
}
