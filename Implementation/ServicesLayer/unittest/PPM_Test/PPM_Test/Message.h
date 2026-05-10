// Message.h
#ifndef MESSAGE_H
#define MESSAGE_H

#include <cstdlib>
#include <iostream>
#include <string>

/**
 * @class Message
 * @brief Provides logging functionality for different levels of message
 * reporting.
 */
class Message {
public:
  /**
   * @enum Level
   * @brief Defines the reporting levels for messages.
   */
  enum class Level {
    DIAGNOSTIC, /**< Logs all message types: diagnostic, error, and abort. */
    ERROR,      /**< Logs only error and abort messages. */
    ABORT       /**< Logs only abort messages and terminates the program. */
  };

  /**
   * @brief Sets the current reporting level.
   * @param level The desired reporting level.
   */
  static void setReportingLevel(const Level &level);

  /**
   * @brief Logs a message with the specified level, ID, and text.
   * @param level The level of the message (DIAGNOSTIC, ERROR, ABORT).
   * @param message_id An integer ID for the message.
   * @param message_text The text content of the message.
   */
  static void logMessage(const Level &level, const int &message_id,
                         const std::string &message_text);

private:
  static Level currentLevel; /**< Holds the current reporting level setting. */

  /**
   * @brief Outputs a message to standard error based on the current reporting
   * level.
   * @param level The level of the message.
   * @param message_id An integer ID for the message.
   * @param message_text The text content of the message.
   */
  static void outputMessage(const Level &level, const int &message_id,
                            const std::string &message_text);

  /**
   * @brief Handles abort messages and terminates the program.
   * @param message_id An integer ID for the abort message.
   * @param message_text The text content of the abort message.
   */
  static void abortProgram(const int &message_id,
                           const std::string &message_text);

  /**
   * @brief Helper function to convert a Level enum class type to a string.
   * @param level Level to convert to string.
   */
  static std::string levelToString(const Level &level);
};
#endif // MESSAGE_H
