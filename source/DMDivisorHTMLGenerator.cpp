#include <cstdio>

#include "DMDivisorHTMLGenerator.h"
#include "mersenne.h"

string  DMDivisorHTMLGenerator::ConvertToScientificNotation(uint64_t valueInt, const uint32_t n)
{
   int32_t  eValue = 0;
   uint32_t maxE = 0;
   char     tempValue[50];

   if (valueInt == 0)
   {
      return "0";
   }

   for (eValue = 0; ; eValue++)
   {
      if (dmdList[eValue].n == n)
      {
         maxE = dmdList[eValue].e;
         break;
      }

      if (dmdList[eValue].n == 0)
         break;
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
