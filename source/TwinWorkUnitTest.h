#pragma once

#include "PrimeWorkUnitTest.h"

class TwinWorkUnitTest : public PrimeWorkUnitTest
{
public:
   TwinWorkUnitTest(Log *theLog, servertype_t serverType, string workSuffix,
                    workunit_t *wu, TestingProgramFactory *testingProgramFactory);

   ~TwinWorkUnitTest();

private:
   void     LogMessage(WorkUnitTest *masterWorkUnit);
   string   GetResultPrefix(void) { return TWIN_PREFIX; };
};
