#pragma once

#include "gfndivisor.h"
#include "TestingProgram.h"

class PFGWProgram : public TestingProgram
{
public:
   PFGWProgram(Log *theLog, string programName) :
      TestingProgram(theLog, programName) {};

   ~PFGWProgram() override;

   void        SendStandardizedName(Socket *theSocket, uint32_t returnWorkUnit) override;

   [[nodiscard]] const char* GetStandardizedName(void) const override { return "pfgw"; };

   testresult_t   Execute(testtype_t testType);

   void        DetermineVersion(void);

   testresult_t   PRPTest(const char* fileName);

   testresult_t   GFNDivisibilityTest(const char* fileName);

   gfndivisor_t      *GetGFNList(void) { return ip_FirstGFNDivisor; };

private:
   testresult_t   ParseTestResults(testtype_t testType);

   void        AddGFNDivisorToList(int32_t n, int64_t k, char *divisor);

   void        DetermineDecimalLength(void);

   gfndivisor_t      *ip_FirstGFNDivisor;
};
