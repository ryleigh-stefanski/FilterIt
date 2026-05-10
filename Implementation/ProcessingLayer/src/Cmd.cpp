#include "Cmd.h"
#include <string>
#include <iostream>

#include "IFilter.h"
#include "TestFilter.h"
#include "Frame.h"
//#include "Reddify.h"
//#include "Anaglyph.h"

#include "Message.h"


Cmd::Cmd() {

}

IFilter* Cmd::getFilter(std::string filterName) {
	IFilter* out;
	std::string filterCheck;
	for (char& c : filterName) {
		filterCheck += std::toupper(c);
	}
	if (filterCheck == "FRAME") {
		return NewFrame();
	}
	else if (filterCheck == "REDDIFY") {
		// return NewReddify();
		Message::logMessage(Message::Level::DIAGNOSTIC, 1, "Filter {" + filterName + "} is not implemented");
		return nullptr;
	}
	else if (filterCheck == "ANAGLYPH") {
		// return NewAnaglyph();
		Message::logMessage(Message::Level::DIAGNOSTIC, 1, "Filter {" + filterName + "} is not implemented");
		return nullptr;
	}
	else if (filterCheck == "TEST") {		// Checks for test filter, which is not a real filter in terms of our architecture, but needed for testing of subclasses.
		IFilter* test = new TestFilter();
		return test;
	}
	else {
		Message::logMessage(Message::Level::DIAGNOSTIC, 1, "Filter " + filterCheck + " is not a valid filter");
		return nullptr;
	}
}

Cmd::~Cmd() {

}