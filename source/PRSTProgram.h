#pragma once

#include "TestingProgram.h"

class PRSTProgram : public TestingProgram
{
public:
   PRSTProgram(Log* theLog, string programName) :
      TestingProgram(theLog, programName) {};

   [[nodiscard]] const char* GetStandardizedName(void) const override { return "prst"; };

   testresult_t   Execute(testtype_t testType);

   void        DetermineVersion(void);

private:
   testresult_t   ParseTestResults(testtype_t testType);

   bool        IsPerformingProthTest(void);
};
