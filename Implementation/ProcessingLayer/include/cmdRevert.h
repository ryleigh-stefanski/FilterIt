#ifndef CmdRevert_H
#define CmdRevert_H
#include "Cmd.h"
#include <string>

/**
* @class CmdRevert
* @brief Class allowing for the reverting of the parameter values of a Filter back to default
*/
class CmdRevert : public Cmd
{
private:
    std::string filterName; // Name of the Filter being reverted
public:
    /**
    * @brief Creates a new CmdRevert object
    * @param filter The name of the filter whose values are being reverted to default
    */
    CmdRevert(std::string filter);

    /**
    * @brief Reverts the parameters of a filter back to their default values as specified by the Filter definitions
    */
    void execute();
    ~CmdRevert();
};

#endif