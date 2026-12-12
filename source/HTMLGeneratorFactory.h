#ifndef _HTMLGeneratorFactory_

#define _HTMLGeneratorFactory_

#include "HTMLGenerator.h"

class HTMLGeneratorFactory
{
public:
   static HTMLGenerator   *GetHTMLGenerator(globals_t *globals);
};

#endif // #ifndef _HTMLGeneratorFactory_
