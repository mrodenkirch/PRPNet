#pragma once

#include "TestingProgram.h"

class CycloProgram : public TestingProgram
{
public:
   CycloProgram(Log *theLog, string programName) :
      TestingProgram(theLog, programName) {};

   void        SendStandardizedName(Socket *theSocket, uint32_t returnWorkUnit);

   string      GetStandardizedName() { return "cyclo"; };

   testresult_t   Execute(testtype_t testType);

   void        DetermineVersion();

private:
   testresult_t   ParseTestResults(testtype_t testType);
};
