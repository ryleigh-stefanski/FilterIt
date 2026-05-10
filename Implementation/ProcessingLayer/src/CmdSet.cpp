#include "CmdSet.h"
#include <stdexcept>

#include "IFilter.h"

CmdSet::CmdSet(std::string filterName, std::string paramName, std::string paramValue){
    this->filterName = filterName;
    this->param = new Param(paramName, paramValue);
}

CmdSet::~CmdSet(){

}

void CmdSet::execute(){
    IFilter* filter = getFilter(filterName);
    filter->setParameter(param);
}

