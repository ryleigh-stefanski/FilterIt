#include "pch.h"
#include "PPM_Image_test.h"

using namespace std;


// Main function that calls the tests
int main() {
    Message::logMessage(Message::Level::DIAGNOSTIC, 301, "Starting all tests.");
    Message::setReportingLevel(Message::Level::DIAGNOSTIC);
    cout << "\n" << endl;
    cout << "\n" << endl;

    // Run PPM_Image tests
    testLoadImage();
    cout << "\n" << endl;
    testApplyFilter();
    cout << "\n" << endl;
    /*testDisplayImageInfo();
    cout << "\n" << endl;*/
    getWidth();
    cout << "\n" << endl;
    getHeight(); 
    cout << "\n" << endl;
    testSetPixel();
    cout << "\n" << endl;
    testGetPixel();
    cout << "\n" << endl;
    testTracing();
    cout << "\n" << endl;
    testSaveImage();
    cout << "\n" << endl;
    cout << "\n\n" << endl;

    cout << "\n" << endl;
    Message::logMessage(Message::Level::DIAGNOSTIC, 301, "All tests completed successfully.");
    return 0;
}
