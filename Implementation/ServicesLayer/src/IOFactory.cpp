#include "IOFactory.h"
#include "JPEG_Reader.h"
#include "JPEG_Writer.h"

IImageReader* IOFactory::createJPEGReader() {
    return new JPEG_Reader();
}

IImageWriter* IOFactory::createJPEGWriter() {
    return new JPEG_Writer();
}
