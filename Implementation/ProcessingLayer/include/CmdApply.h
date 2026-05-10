#ifndef CmdApply_H
#define CmdApply_H
#include "Cmd.h"
#include <string>

class IPPM_Image;


/**
 * @class CmdApply
 * @brief Allows for the application of an indicated filter on the image
*/
class CmdApply : public Cmd
{
private:
    std::string filterName; // Filter being applied
    IPPM_Image* image;      // Image being edited
public:
    /**
     * @brief constructor for CmdApply
     * @param filterName Name of the Filter being applied
     * @param image IPPM_Image file to have filter applied on
    */
    CmdApply(std::string filterName, IPPM_Image* image);
    
    /**
     * @brief Applies the filter to the image set when CmdApply is created
    */
    void execute();

    ~CmdApply();
};


#endif

