#ifndef _DMDivisorHTMLGenerator_

#define _DMDivisorHTMLGenerator_

#include "HTMLGenerator.h"
#include "DMDivisorServerHelper.h"

class DMDivisorHTMLGenerator : public HTMLGenerator
{
public:
   explicit DMDivisorHTMLGenerator(globals_t* theGlobals) : HTMLGenerator(theGlobals) {};

   void     ServerStats(void) override;

protected:
   bool     SendSpecificPage(string thePage) override;

   void     PendingTests();
   void     DivisorsFound();

   void     SendLinks(void) override;

   ServerHelper* GetServerHelper(void) override { return new DMDivisorServerHelper(ip_DBInterface, ip_Log); }

private:
   void     ConvertToScientificNotation(int32_t n, int64_t valueInt, string& valueStr);
};


#endif // #ifndef _DMDivisorHTMLGenerator_
