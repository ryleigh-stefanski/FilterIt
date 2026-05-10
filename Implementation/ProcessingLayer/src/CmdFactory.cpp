#include "CmdFactory.h"
#include "IPPM_Image.h"
#include "CmdApply.h"
#include "cmdRevert.h"
#include "CmdSet.h"
#include <string>

CmdFactory::CmdFactory() {

}


ICmd* CmdFactory::NewCmdApply(std::string filterName, IPPM_Image* imageFile) {
	return new CmdApply(filterName, imageFile);
}

ICmd* CmdFactory::NewCmdRevert(std::string filterName) {
	return new CmdRevert(filterName);
}

ICmd* CmdFactory::NewCmdSet(std::string filterName, std::string paramName, std::string paramValue) {
	return new CmdSet(filterName, paramName, paramValue);
}

CmdFactory::~CmdFactory() {

}

ICmdFactory* NewCmdFactory() {
	return new CmdFactory();
}