#pragma once

#include "TestingProgram.h"

class GFNDivisorProgram : public TestingProgram
{
public:
   GFNDivisorProgram(Log* theLog, string programName) :
      TestingProgram(theLog, programName) {
   };

   [[nodiscard]] const char* GetStandardizedName(void) const override { return "gfndsieve"; };

   testresult_t   Execute(servertype_t serverType, uint32_t n, uint64_t minK, uint64_t maxK);

   testresult_t   Execute(testtype_t testType) { return TR_CANCELLED; };

   testresult_t   ParseTestResults(testtype_t testType) { return TR_CANCELLED; };

   void        DetermineVersion(void);

private:
   bool        GetLineWithTestResult(char* line, uint32_t lineLength);

   testresult_t   ParseTestResults();

   string         is_ProgramName;
};
