#ifndef ICMD_FACTORY_H
#define ICMD_FACTORY_H

#include <string>

class ICmd;
class IPPM_Image;

/**
 * @brief Interface for the command factory (CmdFactory).
 *
 * Provides methods to create instances of different command types using the factory method pattern.
 */
class ICmdFactory {
public:
    /**
     * @brief Creates a new `CmdApply` command.
     *
     * @param filterName The name of the filter to apply.
     * @param image A pointer to the image object on which the filter will be applied.
     * @return A pointer to the created `CmdApply` command.
     */
    virtual ICmd* NewCmdApply(std::string filterName, IPPM_Image* image) = 0;

    /**
     * @brief Creates a new `CmdRevert` command.
     *
     * @param filterName The name of the filter to revert to its default parameters.
     * @return A pointer to the created `CmdRevert` command.
     */
    virtual ICmd* NewCmdRevert(std::string filterName) = 0;

    /**
     * @brief Creates a new `CmdSet` command.
     *
     * @param filterName The name of the filter to set parameters for.
     * @param paramName The name of the parameter to set.
     * @param paramValue The value of the parameter to set.
     * @return A pointer to the created `CmdSet` command.
     */
    virtual ICmd* NewCmdSet(std::string filterName, std::string paramName, std::string paramValue) = 0;
};

/**
 * @brief Factory method to create an instance of a command factory.
 *
 * @return A pointer to a new `ICmdFactory` instance.
 */
ICmdFactory* NewCmdFactory();

#endif

