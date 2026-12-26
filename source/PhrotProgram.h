#pragma once

#include "TestingProgram.h"

class PhrotProgram : public TestingProgram
{
public:
   PhrotProgram(Log *theLog, string programName) :
      TestingProgram(theLog, programName) {};

   [[nodiscard]] const char* GetStandardizedName(void) const override { return "phrot"; };

   testresult_t   Execute(testtype_t testType);

   void        DetermineVersion(void);

private:
   testresult_t   ParseTestResults(testtype_t testType);
};
