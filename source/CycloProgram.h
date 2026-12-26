#pragma once

#include "TestingProgram.h"

class CycloProgram : public TestingProgram
{
public:
   CycloProgram(Log *theLog, string programName) :
      TestingProgram(theLog, programName) {};

   [[nodiscard]] const char* GetStandardizedName(void) const override { return "cyclo"; };

   testresult_t   Execute(testtype_t testType);

   void        DetermineVersion(void);

private:
   testresult_t   ParseTestResults(testtype_t testType);
};
