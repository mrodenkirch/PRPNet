#pragma once

#include "TestingProgram.h"
#include "dmdivisor.h"

class DMDivisorProgram : public TestingProgram
{
public:
   DMDivisorProgram(Log* theLog, string programName) :
      TestingProgram(theLog, programName) {
   };

   ~DMDivisorProgram() override;

   void        SendStandardizedName(Socket* theSocket, uint32_t returnWorkUnit);

   string      GetStandardizedName(void) { return "dmdsieve"; };

   testresult_t   Execute(servertype_t serverType, uint32_t n, uint64_t minK, uint64_t maxK);

   testresult_t   Execute(testtype_t testType) { return TR_CANCELLED; };

   testresult_t   ParseTestResults(testtype_t testType) { return TR_CANCELLED; };

   void        DetermineVersion(void);

   dmdivisor_t* GetDMDivisorList(void) { return ip_FirstDMDivisor; };

private:
   bool        GetLineWithTestResult(char* line, uint32_t lineLength);
   void        AddDMDivisorToList(const char* divisor);

   testresult_t   ParseTestResults();

   string         is_ProgramName;
   dmdivisor_t   *ip_FirstDMDivisor;
};
