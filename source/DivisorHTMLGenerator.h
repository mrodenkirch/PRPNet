#pragma once

#include "HTMLGenerator.h"

class DivisorHTMLGenerator : public HTMLGenerator
{
public:
   explicit DivisorHTMLGenerator(globals_t* theGlobals) : HTMLGenerator(theGlobals) {};

   void     ServerStats() override;

protected:
   bool     SendSpecificPage(const string& thePage) override;

   void     SendLinks() override;

   void     PendingTests();
   void     DivisorsFound();

   virtual string GetDivisorTypeName() = 0;

   virtual string ConvertToScientificNotation(uint64_t valueInt, uint32_t n) = 0;
};
