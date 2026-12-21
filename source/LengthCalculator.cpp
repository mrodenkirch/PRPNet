#include <bitset>
#include <cmath>
#include <cstring>
#include <vector>

#include "defs.h"
#include "LengthCalculator.h"
#include "SQLStatement.h"

void    LengthCalculator::InitializePrimeSieve(void)
{
   // Don't redo the sieve.
   if (!ip_PrimeTable.empty())
   {
      return;
   }

   vector<int32_t> lowPrimes = {3};
   // Make sure this is large enough to hold all of the primes we need.

   // Find all primes below 1e4.  This will allow us to sieve
   // find all primes up to 1e8 and store them in the array
   for (int32_t p = 5; p < 10000; p += 2)
   {
      for (const auto minP : lowPrimes)
      {
         if (minP * minP > p)
         {
            lowPrimes.push_back(p);
            break;
         }
         if (p % minP == 0)
             break;
      }
   }

   constexpr int32_t primeLimit = 100000000;
   constexpr int32_t sieveSize = primeLimit / 2;

   // We're really not concerned with memory usage as this is temporary
   bitset<sieveSize> sieve(false);

   for (const auto lowPrime : lowPrimes)
   {
      // Get the current low prime.  Start sieving at 3x that prime
      // since 1x is prime and 2x is divisible by 2.
      // sieve[1] = 3, sieve[2] = 5, etc.
      int32_t composite = lowPrime * 3;
      int32_t sievePtr = (composite - 1) >> 1;

      while (composite < primeLimit)
      {
         // composite will always be odd, so add 2*lowPrimes[i]
         sieve.set(sievePtr, true);
         sievePtr += lowPrime;
         composite += (lowPrime << 1);
      }
   }

   for (int32_t i = 1; i < sieveSize; i++)
   {
      if (sieve.test(i))
      {
         // Convert the value back to an actual prime
         ip_PrimeTable.push_back((i << 1) + 1);
      }
   }
}

double   LengthCalculator::CalculateDecimalLength(const int64_t intK, const int32_t intB, const int32_t intN, const int32_t intD) const
{
   double    doubleK, doubleB, doubleN, doubleD;
   double    unroundedLength;

   switch (ii_ServerType)
   {
      case ST_CULLENWOODALL:
         doubleB = (double) intB;
         doubleN = (double) intN;
         doubleK = (double) intK;
         unroundedLength = log10(doubleB) * doubleN + log10(doubleK);
         break;

      case ST_GFN:
         if (intB < intN)
         {
            doubleB = (double) intB;
            doubleN = (double) intN;
         }
         else
         {
            doubleN = (double) intB;
            doubleB = (double) intN;
         }
         unroundedLength = log10(doubleB) * doubleN;
         break;
 
      case ST_LEYLAND:
      case ST_LIFCHITZ:
         doubleB = (double) intB;
         doubleN = (double) intN;
         unroundedLength = log10(doubleB) * doubleN;
         break;

      case ST_HYPERCW:
         doubleB = (double) intB;
         doubleN = (double) intN;
         unroundedLength = log10(doubleB) * doubleN + log10(doubleN) * doubleB;
         break;
         
      case ST_CYCLOTOMIC:
         doubleB = (double) abs(intB);
         doubleN = (double) intN;
         unroundedLength = log10(doubleB) * doubleN;
         break;

      case ST_CAROLKYNEA:
         doubleB = (double) (intB);
         doubleN = (double) (intN * 2);
         unroundedLength = log10(doubleB) * doubleN;
         break;

      case ST_WAGSTAFF:
         doubleB = 2.0;
         doubleN = (double) intN;
         unroundedLength = log10(doubleB) * doubleN - log10(3.0);
         break;

      case ST_SIERPINSKIRIESEL:
      case ST_FIXEDBKC:
      case ST_FIXEDBNC:
         doubleK = (double)intK;
         doubleB = (double)intB;
         doubleN = (double)intN;
         doubleD = (double)intD;

         unroundedLength = log10(doubleB) * doubleN + log10(doubleK) - log10(doubleD);
         break;

      case ST_TWIN:
      case ST_SOPHIEGERMAIN:
      case ST_TWINANDSOPHIE:
         doubleK = (double) intK;
         doubleB = (double) intB;
         doubleN = (double) intN;

         unroundedLength = log10(doubleB) * doubleN + log10(doubleK);
         break;

      case ST_GENERIC:
         return 1.0;

      default:
         return 0.0;
   }

   return floor(unroundedLength + 1.0);
}

void     LengthCalculator::CalculateDecimalLengths(Socket *theSocket)
{
   double    decimalLength = 0.0, previousDecimalLength;
   int32_t   previousN, primeIndex;
   int32_t   intB, intN, count;
   int64_t   theK;
   char      candidateName[NAME_LENGTH+1];
   double    previousValue, tenth = 0.1;
   const char *selectSQL = "select CandidateName, k, b, n " \
                           "  from Candidate " \
                           " where DecimalLength = 0 " \
                           "order by n " \
                           " limit 12345 ";
   const char *updateSQL = "update Candidate " \
                           "   set DecimalLength = ?" \
                           " where CandidateName = ?";
   
   SQLStatement* selectStatement = new SQLStatement(ip_Log, ip_DBInterface, selectSQL);
   selectStatement->BindSelectedColumn(candidateName, NAME_LENGTH);
   selectStatement->BindSelectedColumn(&theK);
   selectStatement->BindSelectedColumn(&intB);
   selectStatement->BindSelectedColumn(&intN);

   SQLStatement* updateStatement = new SQLStatement(ip_Log, ip_DBInterface, updateSQL);
   updateStatement->BindInputParameter(decimalLength);
   updateStatement->BindInputParameter(candidateName, NAME_LENGTH, false);

   do
   {
      if (ii_ServerType == ST_FACTORIAL)
      {
         previousN = 0;
         previousDecimalLength = 0;
         previousValue = 1.0;
      }

      if (ii_ServerType == ST_PRIMORIAL)
      {
         InitializePrimeSieve();
         previousN = 0;
         previousDecimalLength = 0;
         previousValue = 6.0;
         primeIndex = 0;
      }

      // We don't want to retrieve all candidates without a length in one cursor it
      // it will take time to allocate the memory and the connecting client might not
      // wait long enough.  By breaking it apart into multiple selects, the server
      // can respond to the client much faster, hopefully avoiding a client timeout.
      count = 0;
      while (selectStatement->FetchRow(false))
      {
         switch (ii_ServerType)
         {
            case ST_GENERIC:
               // Default the length.  The client will compute a more accurate length.
               decimalLength = (double) strlen(candidateName);
               break;

            case ST_FACTORIAL:
               if (previousN != intN)
               {
                  while (previousN < intN)
                  {
                     previousN++;
                     previousValue *= (double) previousN;
                     while (previousValue > 10.0)
                     {
                        previousValue *= tenth;
                        previousDecimalLength++;
                     }
                  }
               }

               decimalLength = previousDecimalLength;
               break;

            case ST_MULTIFACTORIAL:
               decimalLength = 0;
               previousValue = 1.0;
               while (intN > 0)
               {
                  previousValue *= (double) intN;
                  while (previousValue > 10.0)
                  {
                     previousValue *= tenth;
                     decimalLength++;
                  }

                  intN -= intB;
               }
               break;

            case ST_PRIMORIAL:
               if (previousN != intN)
               {
                  while (ip_PrimeTable[primeIndex] < intN)
                  {
                     primeIndex++;
                     previousValue *= (double) ip_PrimeTable[primeIndex];
                     while (previousValue > 10.0)
                     {
                        previousValue *= tenth;
                        previousDecimalLength++;
                     }
                  }
               }

               decimalLength = previousDecimalLength;
               break;
         }

         count++;

         updateStatement->SetInputParameterValue(floor(decimalLength) + 1, true);
         updateStatement->SetInputParameterValue(candidateName);

         if (updateStatement->Execute())
            ip_DBInterface->Commit();
         else
            ip_DBInterface->Rollback();

         if (theSocket && (count % 1000 == 0))
            theSocket->Send("keepalive");
      }
   } while (count > 0);

   delete selectStatement;
   delete updateStatement;
}
