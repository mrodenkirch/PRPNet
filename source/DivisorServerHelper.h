#pragma once

#include "defs.h"
#include "server.h"
#include "ServerHelper.h"
#include "Log.h"
#include "DBInterface.h"

class DivisorServerHelper : public ServerHelper
{
public:
   DivisorServerHelper(DBInterface* dbInterface, Log* log) : ServerHelper(dbInterface, log) {};

   DivisorServerHelper(DBInterface* dbInterface, globals_t* globals) : ServerHelper(dbInterface, globals) {};

   int32_t  ComputeHoursRemaining() override;

   void     ExpireTests(bool canExpire, int32_t delayCount, delay_t* delays) override;

   void     UnhideSpecials(int32_t unhideSeconds) override {};

   void     LoadABCFile(string abcFile) override {};

protected:
   virtual string GetDivisorTypeName() = 0;
};
