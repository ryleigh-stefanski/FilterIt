/*
Description:
Interface for AFilterClass.
Inherits from IFilter
Uses V4 (factory method), so the .h file has a static method t
hat creates AFilterClass.
Depends On:
IFilter
Depended on by:
AFilterClass
Factory Method (V4)
Singelton
*/

#ifndef IAFILTERCLASS_H
#define IAFILTERCLASS_H

#include "IFilter.h"
#include <string>

class IAFilterClass : public IFilter {
public:
  IAFilter();
  virtual ~IAFilterClass();

  static IAFilterClass *NewAFilterClass();
};

#endif
