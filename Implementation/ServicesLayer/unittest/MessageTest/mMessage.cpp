// MessageTest.cpp : Defines the entry point for the console application.

#include "Message.h"
#include <iostream>

int main(int argc, char *argv[]) {
  std::cout << "Setting reporting level to Diagnostic..\n";
  Message::setReportingLevel(Message::Level::DIAGNOSTIC);
  Message::logMessage(Message::Level::DIAGNOSTIC, 1, "Diagnostic, 1");
  Message::logMessage(Message::Level::ERROR, 2, "Error, 2");
  std::cout << "\n";

  std::cout << "Setting reporting level to Error..\n";
  Message::setReportingLevel(Message::Level::ERROR);
  Message::logMessage(Message::Level::DIAGNOSTIC, 1, "Diagnostic, 1");
  Message::logMessage(Message::Level::ERROR, 2, "Error, 2");
  std::cout << "\n";

  std::cout << "Setting reporting level to Abort..\n";
  Message::setReportingLevel(Message::Level::ABORT);
  Message::logMessage(Message::Level::DIAGNOSTIC, 1, "Diagnostic, 1");
  Message::logMessage(Message::Level::ERROR, 2, "Error, 2");
  Message::logMessage(Message::Level::ABORT, 3, "Abort, 3");
  std::cout << "\n";

  return 0;
}
