#pragma once

#include "PrimeWorkUnitTest.h"

class MainWorkUnitTest : public PrimeWorkUnitTest
{
public:
   MainWorkUnitTest(Log *theLog, servertype_t serverType, string workSuffix,
                    workunit_t *wu, TestingProgramFactory *testingProgramFactory);

   ~MainWorkUnitTest();

private:
   void     LogMessage(WorkUnitTest *masterWorkUnit);
   string   GetResultPrefix() { return MAIN_PREFIX; };
};
