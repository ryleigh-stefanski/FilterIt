#include "IPPM_Image.h"
#include "PPM_Image.h"
#include "IFilter.h"
#include "Frame.h"
#include "Param.h"
#include <iostream>

using namespace std;

int main() {
	IFilter* frameTest = NewFrame();
	IPPM_Image* testImage = new PPM_Image();
	testImage->loadImage("sample.ppm");

	cout << "Testing with Default Parameter Values (Black Frame, 5 px Thick)..." << endl;

	frameTest->apply(testImage);
	testImage->saveImage("./testDefault.ppm");

	cout << "Verify manually by checking testDefault.ppm file in same directory as unit test..." << endl << endl;

	cout << "Changing Color Parameter to cf7a30 (brown)..." << endl;

	frameTest->setParameter(new Param("color", "cf7a30"));
	frameTest->apply(testImage);
	testImage->saveImage("./testColorChange.ppm");

	cout << "Verify with testColorChange.ppm file" << endl << endl;

	cout << "Changing thickness parameter to 25... should display brown border of 25 px thickness" << endl;
	frameTest->setParameter(new Param("thickness", "25"));
	frameTest->apply(testImage);
	testImage->saveImage("./testThicknessChange.ppm");
	cout << "Verify File: testThicknessChange.ppm" << endl << endl;

	cout << "Reverting Parameters to Default (Black, 5px)" << endl;

	frameTest->revert();

	frameTest->apply(testImage);

	cout << "Verify in testOutput.ppm file... Should display a larger brown border with a smaller black border overlayed" << endl;

	testImage->saveImage("./testOutput.ppm");

	return 0;
}
