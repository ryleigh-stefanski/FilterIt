/*
Descripton:
Each group	AFilterClass
Implements IAFilterClass.
Is created via V4.
For setting parameters, accepts a Param,
then gets its value in the format it needs and sets the appropriate parameter.
For executing the filter, accepts a PPM_Image and
applies its processing on this PPM_Image.

Depends on:
IAFilterClass
IPPM_Image
Param
*/

#ifndef AFILTERCLASS_H
#define AFILTERCLASS_H

#include "IAFilterClass.h"
#include "IPPM_Image.h"
#include "Param.h"

class AFilterClass : public IAFilterClass {
public:
  AFilterClass();
  virtual ~AFilterClass();

  // For setting parameters, accepts a Param
  // gets its value in the format it needs and sets the appropriate parameter
  void setParam(Param *param) override;

  // For executing the filter, accepts a PPM_Image applies its processing on
  // this PPM_Image.
  void apply(IPPM_Image *image) override;
};
#endif
