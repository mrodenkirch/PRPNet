#ifndef _PrimeHTMLGenerator_

#define _PrimeHTMLGenerator_

#include <string>
#include "HTMLGenerator.h"
#include "ServerHelper.h"

enum sss_t { BY_K, BY_B, BY_N, BY_Y };

class PrimeHTMLGenerator : public HTMLGenerator
{
public:
   explicit PrimeHTMLGenerator(globals_t *theGlobals) : HTMLGenerator(theGlobals) {};

   void     PendingTests(void);

   void     PrimesByUser(void);

   void     PrimesByTeam(void);

   void     AllPrimes(void);

   void     GFNDivisorsByUser(void);

   bool     CanCheckForGFNs(void);

   void     UserStats(void) override;
   void     UserTeamStats(void) override;
   void     TeamUserStats(void) override;
   void     TeamStats(void) override;

protected:
   bool          SendSpecificPage(string thePage) override;
   ServerHelper *GetServerHelper(void) override;

   void     SendLinks() override;
};

#endif // #ifndef _PrimeHTMLGenerator_
