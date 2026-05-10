#ifndef JPEG_IO_PROXY_H
#define JEPG_IO_PROXY_H

#include <string>

class IJPEG_Reader;
class IJPEG_Writer;

class JPEG_IO_Proxy {
private:
	static IJPEG_Reader* _TheReader;
	static IJPEG_Writer* _TheWriter;
public:
	// The following methods may be called only from JPEG_Reader.cpp
	static int Read_JPEG(IJPEG_Reader* theCaller, std::string filename);
	static int Write_JPEG(IJPEG_Writer* theCaller, int height, int width, std::string filename);

	// These are the callbacks triggered by calls to JPEG_IO_Proxy::Read_JPEG
	static void SetDimensions(int height, int width);
	static void SetRow(int iRow, unsigned char* pRowData);

	// This the the callback triggered by calls to JPEG_IO_Proxy::Write_JPEG
	static unsigned char* GetRow(int iRow);
};
#endif