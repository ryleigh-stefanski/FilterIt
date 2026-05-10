#ifndef CMD_FACTORY_H
#define CMD_FACTORY_H

#include "ICmdFactory.h"
#include "string"

class ICmd;

/**
* @class CmdFactory
* @brief Class Factory for Cmd Classes
*/
class CmdFactory : public ICmdFactory {
public:
	CmdFactory();

	/**
	* @brief Creates a new CmdApply object
	* @param filterName Name of the Filter being applied
	* @param imageFile IPPM_Image pointer being edited
	* @return A new CmdApply object, as an ICmd pointer
	*/
	ICmd* NewCmdApply(std::string filterName, IPPM_Image* imageFile);

	/**
	* @brief Creates a new CmdRevert object
	* @param filterName Name of the Filter whose parameters should be reverted to default
	* @return A new CmdRevert object, as an ICmd pointer
	*/
	ICmd* NewCmdRevert(std::string filterName);

	/**
	* @brief Creates a new CmdSet object
	* @param filterName Name of the filter whose parameters are being changed
	* @param paramName Name of the parameter whose value is being changed
	* @param paramValue New parameter value
	* @return A new CmdSet object, as an ICmd pointer
	*/
	ICmd* NewCmdSet(std::string filterName, std::string paramName, std::string paramValue);
	~CmdFactory();
};

#endif