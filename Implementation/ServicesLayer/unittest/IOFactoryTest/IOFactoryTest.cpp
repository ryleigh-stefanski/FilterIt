#include "IIOFactory.h"
#include "IImageReader.h"
#include "IImageWriter.h"
#include <iostream>
namespace IOFactory
{
    /*
    IIOFactory* IOFactory::createFactory() //create factory
    {
        std::cout << "Facotry Creation: Success." << std::endl;
    }
    */

    IImageReader* IOFactory::createReader() //create reader
    {
        std::cout << "Reader Creation: Success" << std::endl;
    }

    IImageWriter* IOFactory::createWriter() //create writer
    {
        std::cout << "Writer Creation: Success" << std::endl;
    }
}
