#include "TestFilter.h"
#include <iostream>

TestFilter::TestFilter() {
	parameter = defaultParamter;
}

void TestFilter::setParameter(Param* param) {
	std::cout << "Original Parameter Value for Test Filter: " + parameter->getValue() << std::endl;
	parameter = param;
	std::cout << "Parameter value after running setParameter: " << parameter->getValue() << std::endl;
}

void TestFilter::revert() {
	parameter = defaultParamter;
	std::cout << "Value after revert: " + parameter->getValue() + "\nvalue of default: " + defaultParamter->getValue() << std::endl;
}

void TestFilter::apply(IPPM_Image* image) {
	std::cout << "Test Filter Apply Succeeded" << std::endl;
}

TestFilter::~TestFilter() {
	delete parameter;
}