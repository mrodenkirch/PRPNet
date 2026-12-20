#pragma once

#include <string>
#include "HTMLGenerator.h"
#include "ServerHelper.h"

enum sss_t { BY_K, BY_B, BY_N, BY_Y };

class PrimeHTMLGenerator : public HTMLGenerator
{
public:
   explicit PrimeHTMLGenerator(globals_t *theGlobals) : HTMLGenerator(theGlobals) {};

   void     PendingTests();

   void     PrimesByUser();

   void     PrimesByTeam();

   void     AllPrimes();

   void     GFNDivisorsByUser();

   bool     CanCheckForGFNs();

   void     UserStats() override;
   void     UserTeamStats() override;
   void     TeamUserStats() override;
   void     TeamStats() override;

protected:
   bool          SendSpecificPage(string thePage) override;
   ServerHelper *GetServerHelper() override;

   void     SendLinks() override;
};
