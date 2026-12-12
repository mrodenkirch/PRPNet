#ifndef _SimplePrimeHTML_

#define _SimplePrimeHTML_

#include "PrimeHTMLGenerator.h"

class SimplePrimeHTML : public PrimeHTMLGenerator
{
public:
   SimplePrimeHTML(globals_t *theGlobals, const sss_t summarizedBy) : PrimeHTMLGenerator(theGlobals), summarizedBy(summarizedBy) {};

   void     ServerStats(void) override;

private:
   void     ServerStatsHeader(void) const;

   const sss_t    summarizedBy;
};

#endif // #ifndef _SimplePrimeHTML_
