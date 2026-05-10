// Exists only for the purpose of allowing a test filter to be used with testing
// Not in proper format
// Not using singleton
// Just needed because otherwise Cmd's getFilter will only return a nullptr and the functions of CmdSet, CmdRevert and CmdApply cannot be used

#if !defined(TEST_FILTER_H)
#define TEST_FILTER_H

#include "IFilter.h"
#include "Param.h"

class TestFilter : public IFilter {
public:
	TestFilter();
	Param* parameter;
	Param* defaultParamter = new Param("Test", "Yay");
	void setParameter(Param* param);
	void apply(IPPM_Image* image);
	void revert();
	~TestFilter();
};

#endif