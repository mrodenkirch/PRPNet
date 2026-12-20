#pragma once

#include "HTMLGenerator.h"
#include "GFNDivisorServerHelper.h"

class GFNDivisorHTMLGenerator : public HTMLGenerator
{
public:
   explicit GFNDivisorHTMLGenerator(globals_t* theGlobals) : HTMLGenerator(theGlobals) {};

   void     ServerStats() override;

protected:
   bool     SendSpecificPage(string thePage) override;

   void     PendingTests();
   void     DivisorsFound();

   void     SendLinks() override;

   ServerHelper* GetServerHelper() override { return new GFNDivisorServerHelper(ip_DBInterface, ip_Log); }

private:
   void     ConvertToScientificNotation(int64_t valueInt, string& valueStr);
};
