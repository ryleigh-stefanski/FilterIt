#include "CmdFactory.h"
#include "Cmd.h"
#include "ReadCmd.h"
#include "Message.h"
#include <iostream>
#include <sstream>

ReadCmd::ReadCmd(const std::string& filename, IPPM_Image* image){
    m_file = std::ifstream(filename);
    m_cmdFactory = NewCmdFactory();
    m_image = image;
}

ICmd* ReadCmd::getCmd() {
    if (!m_file.is_open()) {
        Message::logMessage(Message::Level::ERROR, 1, "ReadCmd : File is not open!" );
        return nullptr;
    }

    std::string line;
    if (std::getline(m_file, line)) {
		ICmd* command = processLine(line);
		return command;
    }
    else {
        Message::logMessage(Message::Level::DIAGNOSTIC, 1, "ReadCmd : Last Line Read.");
        return nullptr;
    }
}

ReadCmd::~ReadCmd() {
    m_file.close();
};

ICmd* ReadCmd::processLine(const std::string& line) {
    // Parse the line and create the appropriate command.
    std::istringstream stream(line);
    std::string commandType;
    stream >> commandType;
    if (commandType == "apply" ) {
        std::string filterName;
        if (!(stream >> filterName)) {
            Message::logMessage(Message::Level::ERROR, 1, "ReadCmd : Syntax error in 'apply' : " + line);
            return nullptr;
        }
        return m_cmdFactory->NewCmdApply(filterName, m_image);
    }
    else if (commandType == "set" ) {
        std::string filterName, paramName, paramValue;
        if (!(stream >> filterName >> paramName >> paramValue)) {
            Message::logMessage(Message::Level::ERROR, 1, "ReadCmd : Syntax error in 'set' : " + line);
            return nullptr;
        }
        return m_cmdFactory->NewCmdSet(filterName, paramName, paramValue);
    }
    else if (commandType == "revert" ) {
        std::string filterName;
        if (!(stream >> filterName)) {
            Message::logMessage(Message::Level::ERROR, 1, "ReadCmd : Syntax error in 'revert' : " + line);
            return nullptr;
        }
        return m_cmdFactory->NewCmdRevert(filterName);
    }
    else {
        Message::logMessage(Message::Level::ERROR, 1, "ReadCmd : Invalid Command Type: " + line);
        return nullptr;
    }
}
