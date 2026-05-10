#include "CmdFactory.h"
#include "ICmd.h"
#include "IPPM_Image_Stub.h"
#include <iostream>

int main() {
	IPPM_Image* testImage = new IPPM_Image_Stub();
	ICmdFactory* testFactory = NewCmdFactory();
	
	ICmd* applyTest = testFactory->NewCmdApply("TEST", testImage);
	ICmd* revertTest = testFactory->NewCmdRevert("TEST");
	ICmd* setTest = testFactory->NewCmdSet("TEST", "Test Variable", "123");

	std::cout << "Testing that NewCmdApply, created a CmdApply, should output: Test Filter Apply Succeeded" << endl;

	applyTest->execute();

	std::cout << endl << "Testing that NewCmdRevert, created a CmdRevert, should output info about the changed variable matching the default value for Test Filter" << endl;

	revertTest->execute();

	std::cout << endl << "Testing that NewCmdSet creates a CmdSet with the values of TEST for Filter name, Test Variable for parameter name and 123 for parameter value" << endl;

	setTest->execute();

	return 0;
}