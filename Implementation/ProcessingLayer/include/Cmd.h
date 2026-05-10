#ifndef CMD_H
#define CMD_H

#include "ICmd.h"
#include <string>

class IFilter;

/**
* @class Cmd
* @brief Provides common functionality for CmdSet, CmdApply and CmdRevert
*/
class Cmd : public ICmd{
public:
	Cmd();
	/**
	* @brief Creates or access the instance object for the given filter
	* @param filterName String representing the name of a filter
	* @returns Pointer to the filter instance.
	*/
	IFilter* getFilter(std::string filterName);
	~Cmd();
};
#endif