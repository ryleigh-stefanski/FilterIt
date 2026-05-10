#include "./../include/JPEG_IO_Proxy.h"
#include "./jpeg_util_src/JPEG_Util.h"
#include "./../include/JPEG_READER.h"
#include "./../include/JPEG_WRITER.h"

IJPEG_Reader* JPEG_IO_Proxy::_TheReader = 0;
IJPEG_Writer* JPEG_IO_Proxy::_TheWriter = 0;

extern "C" int ReadJPEG(DIMSFUNC, ROWFUNC, const char*);

int JPEG_IO_Proxy::Read_JPEG(IJPEG_Reader* theCaller, std::string filename)
{
	//if (!_TheReader)
	_TheReader = theCaller;
	//int ReadJPEG (DIMSFUNC SetDimensions, ROWFUNC SetRow, const char* inputFileName)
	int retcode = ReadJPEG(&JPEG_IO_Proxy::SetDimensions, &JPEG_IO_Proxy::SetRow, filename.c_str());
	return retcode;
}

extern "C" int WriteJPEG(GETROWFUNC, int, int, const char*);

int JPEG_IO_Proxy::Write_JPEG(IJPEG_Writer* theCaller, int height, int width, std::string filename)
{
	//if (!_TheWriter)
	_TheWriter = theCaller;
	int retcode = WriteJPEG(&JPEG_IO_Proxy::GetRow, height, width, filename.c_str());
	return retcode;
}

// callback methods are below

void
JPEG_IO_Proxy::SetDimensions(int height, int width)
{
	if (_TheReader)
		_TheReader->setDimensions(height, width);
}
void
JPEG_IO_Proxy::SetRow(int iRow, unsigned char* pRowData)
{
	if (_TheReader)
		_TheReader->setRow(iRow, pRowData);
}

unsigned char*
JPEG_IO_Proxy::GetRow(int iRow)
{
	if (_TheWriter)
		return (_TheWriter->getRow(iRow));
	else
		return 0;
}
