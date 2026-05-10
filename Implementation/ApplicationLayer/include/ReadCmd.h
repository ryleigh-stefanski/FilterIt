#ifndef READCMD_H
#define READCMD_H

#include <string>
#include <fstream>

class ICmdFactory;
class ICmd;
class IPPM_Image;

/**
 * @class ReadCmd
 * @brief Responsible for reading and processing commands from a file.
 *
 * The ReadCmd class receives a file name an IPPM_Image type, opens the specified CMD file, and parses it line by line.
 * For each line, it uses a CmdFactory to create a command, which can be one of the types CmdApply,
 * CmdSet, or CmdRevert.
 */
class ReadCmd {
public:
    /**
     * @brief Constructs a ReadCmd with a specified file name.
     * @param filename The name of the CMD file to read and process.
     * @param image The name of the CMD file to read and process.
     */
    ReadCmd(const std::string& filename, IPPM_Image* image );

    /**
     * @brief Destructor for ReadCmd.
     */
    ~ReadCmd();
    
    /**
     * @brief Returns a pointer to a Cmd object from the CMD file.
     * @return A pointer to a Cmd object created from the line.
     */
    ICmd* getCmd();

private:
    std::ifstream m_file; /**< The ifstream of the CMD file to read. */
    ICmdFactory* m_cmdFactory; /**< Factory for creating command objects. */
    IPPM_Image* m_image; /**< IPPM_Image owned by this class. */

    /**
     * @brief Processes a single line from the CMD file.
     * @param line A single line of text from the CMD file.
     * @return A pointer to a Cmd object created from the line.
     */
    ICmd* processLine(const std::string& line);
};

#endif // READCMD_H
