#include "pch.h"
#include "Message.h"

Message::Level Message::currentLevel = Message::Level::DIAGNOSTIC;

void Message::setReportingLevel(const Level &level) { currentLevel = level; }

void Message::logMessage(const Level &level, const int &message_id,
                         const std::string &message_text) {
  if (level == Message::Level::ABORT) {
    abortProgram(message_id, message_text);
  } else {
    outputMessage(level, message_id, message_text);
  }
}

void Message::outputMessage(const Level &level, const int &message_id,
                            const std::string &message_text) {
  switch (currentLevel) {
  case Message::Level::DIAGNOSTIC: {
    std::cerr << "[" << levelToString(level) << "]" << " : " << message_id
              << " | " << message_text << "\n";
    break;
  }
  case Message::Level::ERROR: {
    if (level != Message::Level::DIAGNOSTIC) {
      std::cerr << "[" << levelToString(level) << "]" << " : " << message_id
                << " | " << message_text << "\n";
      break;
    }
  }
  default: {
    break;
  }
  }
}

void Message::abortProgram(const int &message_id,
                           const std::string &message_text) {
  std::cerr << "[ABORT] : " << message_id << " | " << message_text << "\n";
  std::exit(EXIT_FAILURE);
}

std::string Message::levelToString(const Level &level) {
  switch (level) {
  case Message::Level::DIAGNOSTIC: {
    return "DIAGNOSTIC";
    break;
  }
  case Message::Level::ERROR: {
    return "ERROR";
    break;
  }
  default: {
    return "";
    break;
  }
  }
}
