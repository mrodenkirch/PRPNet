#pragma once

#include "TestingProgram.h"

class LLRProgram : public TestingProgram
{
public:
   LLRProgram(Log *theLog, string programName) :
      TestingProgram(theLog, programName) {};

   [[nodiscard]] const char* GetStandardizedName(void) const override { return "llr"; };

   testresult_t   Execute(testtype_t testType);

   void        DetermineVersion(void);

private:
   bool        GetLineWithTestResult(char* line, uint32_t lineLength);

   testresult_t   ParseTestResults(testtype_t testType);
};
