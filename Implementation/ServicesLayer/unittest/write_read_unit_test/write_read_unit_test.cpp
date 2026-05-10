#include <iostream>
#include <vector>
#include <stdexcept>
#include <windows.h>

#include "JPEG_IO_Proxy.h";
#include "JPEG_READER.h";
#include "JPEG_WRITER.h"

using namespace std;


int main()
{
    IJPEG_Reader* reader = nullptr;
    IJPEG_Writer* writer = nullptr;
    unsigned char* ptr = nullptr;
    std::string save_file_name = "saved3.jpg";
    std::string filepath = ".//";    //change this           //put file path here
    std::string read_file_path = filepath + "testimg1.jpg";
    std::string write_file_path = filepath + save_file_name;


    //This will cause a vector error because of the path. Just update it with your current path with the testImage
    try {
        reader = new JPEG_Reader();
        std::cout << "JPEG_Reader successfully created" << std::endl;
    }
    catch (...) {
        std::cout << "Failed to create JPEG_Reader object in m_Sprint_1_test.cpp" << std::endl;
    }

    //creates the writer
    try {
        writer = new JPEG_WRITER();
        std::cout << "JPEG_Writer succesfully  created" << std::endl;
    }
    catch (...) {
        std::cout << "Failed to create JPEG_Writer object in m_Sprint_1_test.cpp" << std::endl;
    }
    //ptr = reader->readImage(filepath);
    unsigned char* buffer = reader->readImage(read_file_path);
    IPPM_Image* ppm = reader->buildPPM(read_file_path);

    //this is a simple filter that increases each pixel value by 50 if it is less than or equal to 200
    for (int i = 0; i < reader->getHeight() * reader->getWidth() * 3; i++) {
        if ((int)*(buffer + i) <= 200) {
             *(buffer + i) += 50;
        }
    }

    //test that ppm is within error range
    double expected_val = 3419; //put in driver
    double actual_val = 0;
    for (int i = 0; i < ppm->ppm.size(); i++) {
        actual_val += ppm->ppm.at(i);
    }
    std::cout << actual_val << std::endl;
    std::cout << "The pictures are " << actual_val / expected_val * 100 << " similar. Expected: > 65%" << std::endl;

    //what is this for??
    ppm_stub image;
    image.resize(10); // Resize to hold 10 pixels
    std::cout << "Image size after resizing: " << image.size() << std::endl;
    image.setElement(0, 255); // Set the first pixel
    unsigned int pixel = image.getElement(0); // Get the first pixel

    //write
    std::cout << "Saving image" << std::endl;
    try {
        writer->saveImg(reader->getHeight(), reader->getWidth(), write_file_path, buffer);
        std::cout << "Image saved successfully" << std::endl;
    }
    catch (...) {
        std::cout << "Could not svae image" << std::endl;
    }


    std::cout << "Test Complete. Will be displayed for 10 seconds and will close" << endl;
    Sleep(10000);
    return 0;
}