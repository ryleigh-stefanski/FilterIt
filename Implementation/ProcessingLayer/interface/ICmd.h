#ifndef ICMD_H
#define ICMD_H

/**
 * @brief Interface for command classes (Cmd).
 *
 * Provides a generic method to execute a command, which will be invoked by the main function.
 */
class ICmd {
public:
    virtual ~ICmd() {};

    /**
     * @brief Executes the command.
     *
     * This function is implemented by derived classes such as CmdApply, CmdRevert, and CmdSet.
     */
    virtual void execute() = 0;
};

#endif

