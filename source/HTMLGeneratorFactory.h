#pragma once

#include "HTMLGenerator.h"

class HTMLGeneratorFactory
{
public:
   static HTMLGenerator   *GetHTMLGenerator(globals_t *globals);
};
