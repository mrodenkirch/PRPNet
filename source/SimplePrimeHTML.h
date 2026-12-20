#pragma once

#include "PrimeHTMLGenerator.h"

class SimplePrimeHTML : public PrimeHTMLGenerator
{
public:
   SimplePrimeHTML(globals_t *theGlobals, const sss_t summarizedBy) : PrimeHTMLGenerator(theGlobals), summarizedBy(summarizedBy) {};

   void     ServerStats() override;

private:
   void     ServerStatsHeader() const;

   const sss_t    summarizedBy;
};
