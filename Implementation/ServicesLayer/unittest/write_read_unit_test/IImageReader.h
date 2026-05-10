#ifndef IIMAGEREADER_H
#define IIMAGEREADER_H

#include <string>
class IPPM_Image;

class IImageReader
{
public:
	IImageReader() {};
	virtual ~IImageReader() {};
	virtual IPPM_Image* buildPPM(std::string input) = 0;
	virtual unsigned char* readImage(std::string f) = 0;
};

#endif