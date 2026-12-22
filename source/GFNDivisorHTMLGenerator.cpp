#include <cstdio>

#include "GFNDivisorHTMLGenerator.h"

string  GFNDivisorHTMLGenerator::ConvertToScientificNotation(uint64_t valueInt, uint32_t n)
{
   int32_t  eValue = 0;
   constexpr uint32_t maxE = 3;
   char     tempValue[50];

   if (valueInt == 0)
   {
      return "0";
   }

   eValue = 0;
   while (valueInt % 10 == 0 && eValue < maxE)
   {
      eValue++;
      valueInt /= 10;
   }

   snprintf(tempValue, 50, "%" PRIu64"e%d", valueInt, eValue);
   return tempValue;
}
