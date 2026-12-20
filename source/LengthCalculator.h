#pragma once

#include <vector>

#include "DBInterface.h"
#include "Log.h"
#include "Socket.h"

class LengthCalculator
{
public:
   LengthCalculator(const servertype_t serverType, DBInterface *dbInterface, Log *theLog)
       : ii_ServerType(serverType), ip_DBInterface(dbInterface), ip_Log(theLog) {};

   [[nodiscard]] double     CalculateDecimalLength(int64_t intK, int32_t intB, int32_t intN, int32_t intD) const;
   void       CalculateDecimalLengths(Socket *theSocket);

private:
   const servertype_t ii_ServerType;
   DBInterface *ip_DBInterface;
   Log         *ip_Log;

   vector<int32_t> ip_PrimeTable;

   void       InitializePrimeSieve(void);
};
