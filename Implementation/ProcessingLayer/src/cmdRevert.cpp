#include "cmdRevert.h"
#include "IFilter.h"
#include <iostream>

CmdRevert::CmdRevert(std::string filter)
{
	filterName = filter;
}
CmdRevert::~CmdRevert()
{

}

void CmdRevert::execute()
{
	IFilter* filter = getFilter(filterName);
	filter->revert();
}