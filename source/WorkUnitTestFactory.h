#pragma once

#include <string>
#include <utility>

#include "Log.h"
#include "WorkUnitTest.h"
#include "TestingProgramFactory.h"
#include "workunit.h"

class WorkUnitTestFactory
{
public:
   WorkUnitTestFactory(Log *theLog, string workSuffix, TestingProgramFactory *testingProgramFactory) : ip_Log(theLog), ip_TestingProgramFactory(testingProgramFactory), is_WorkSuffix(std::move(workSuffix)) {};

   WorkUnitTest *BuildWorkUnitTestList(servertype_t serverType, workunit_t *wu) const;

   void     LoadWorkUnitTest(FILE *saveFile, servertype_t serverType, workunit_t *wu) const;

private:
   Log                     *ip_Log;
   TestingProgramFactory   *ip_TestingProgramFactory;
   const string             is_WorkSuffix;
};
