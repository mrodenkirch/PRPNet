#ifndef _GenericHTML_

#define _GenericHTML_

#include "PrimeHTMLGenerator.h"

class GenericHTML : public PrimeHTMLGenerator
{
public:
   explicit GenericHTML(globals_t *theGlobals) : PrimeHTMLGenerator(theGlobals) {};

   void     ServerStats(void) override;

private:
   void     ServerStatsHeader() const;
};

#endif // #ifndef _GenericHTML_
