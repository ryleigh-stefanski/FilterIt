#ifndef I_FRAME_H
#define I_FRAME_H

#include "IFilter.h"

class Param;
class IPPM_Image;

class IFrame : public IFilter {
public:
	virtual ~IFrame(void) {};
};

/**
* @brief Factory Method for Frame Filter class
* @returns Pointer to Frame Filter object
*/
IFilter* NewFrame();

#endif