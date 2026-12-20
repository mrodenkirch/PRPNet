#pragma once

#include "PrimeHTMLGenerator.h"

class SierpinskiRieselHTML : public PrimeHTMLGenerator
{
public:
   SierpinskiRieselHTML(globals_t *theGlobals) : PrimeHTMLGenerator(theGlobals) {};

private:
   void     ServerStats(void);
};
