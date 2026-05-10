#ifndef PPM_IO_H
#define PPM_IO_H

#include "../include/PPM_Image.h"
#include <string>

class PPM_IO {
public:
    static void enableTracing(bool enable);           // Enable or disable tracing
    static void trace(const PPM_Image& image, const std::string& filePath); // Save image to file if tracing is enabled

private:
    static bool tracing_enabled; // Tracks if tracing is enabled
};

#endif // PPM_IO_H