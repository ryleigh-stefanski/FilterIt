#include "CmdApply.h"
#include "IFilter.h"

CmdApply::CmdApply(std::string filterName, IPPM_Image* image)
{
	this->filterName = filterName;
	this->image = image;
}
CmdApply::~CmdApply()
{

}

void CmdApply::execute()
{
	IFilter* filter = getFilter(filterName);
	filter->apply(image);
}
