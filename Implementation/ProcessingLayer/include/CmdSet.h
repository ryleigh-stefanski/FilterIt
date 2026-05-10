#ifndef CMDSET_H
#define CMDSET_H

#include "Cmd.h"
#include "Param.h"
#include <string>

/**
* @class CmdSet
* @brief Class for allowing a user to change the parameter values of a selected Filter.
*/
class CmdSet : public Cmd{
    private:
        std::string filterName;
        Param* param;
    public:
        /**
        * @brief constructor for the CmdSet class. Creates a param object that will be sent to the IFilter setParameter() method.
        * @param filterName Filter whose parameter is being changed
        * @param paramName Name of the Parameter to be changed
        * @param paramValue New Paramter value
        */
        CmdSet(std::string filterName, std::string paramName, std::string paramValue);

        /**
        * @brief Changes the parameter value for the indicated filter
        */
        void execute();
        ~CmdSet();
};



#endif