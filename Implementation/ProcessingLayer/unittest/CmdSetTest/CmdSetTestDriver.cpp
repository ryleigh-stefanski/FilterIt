#include "CmdSet.h"
#include "CmdApply.h"
#include "cmdRevert.h"
#include "IPPM_Image_Stub.h"
#include <iostream>

int main() {
	IPPM_Image* testImage = new IPPM_Image_Stub();
	CmdSet* test = new CmdSet("TEST", "Test Parameter", "123");
	CmdRevert* testRevert = new CmdRevert("TEST");	// Will be better testable after filter implemented.
	CmdApply* testApply = new CmdApply("TEST", testImage);

	std::cout << "Testing Cmd Set. Passed Parameters:" << endl << "\t Filter Name: TEST \n\t Parameter Name: Test Parameter \n\t Parameter Value: 123" << endl;
	std::cout << "Original Value should differ from changed value, and changed value should be 123" << endl;

	test->execute();

	std::cout << endl << "At the moment CmdRevert can only be tested in a basic way. No Filters exist and are implemented with the singleton, meaning Cmd is using a dummy test filter class, that is not implemented as a singleton or using factories" << endl << "All that is expected is a display of a reverted value, which will be the same as the default value" << endl;

	testRevert->execute();

	std::cout << endl << "Testing CmdApply, All this should do right now is display a message saying the apply method of TestFilter ran" << endl;
	testApply->execute();

	return 0;
}