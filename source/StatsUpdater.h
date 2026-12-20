#pragma once

#include "defs.h"
#include "DBInterface.h"
#include "SQLStatement.h"
#include "Log.h"

class StatsUpdater
{
public:
   inline  StatsUpdater() { ip_CandidateLoader = nullptr; };

   virtual ~StatsUpdater() { if (ip_CandidateLoader) delete ip_CandidateLoader; };

   void     SetDBInterface(DBInterface *dbInterface) { ip_DBInterface = dbInterface; };
   void     SetLog(Log *theLog) { ip_Log = theLog; };
   void     SetNeedsDoubleCheck(int32_t needsDoubleCheck) { ib_NeedsDoubleCheck = needsDoubleCheck; };

   bool     RollupAllStats();

   virtual bool   RollupCandidateGroupStats(bool deleteInsert) { return false; };

protected:
   int32_t       ib_NeedsDoubleCheck;
   DBInterface  *ip_DBInterface;
   SQLStatement *ip_CandidateLoader;
   SQLStatement *ip_CandidateUpdater;
   Log          *ip_Log;

   virtual bool   RollupUserStats() { return false; };
   virtual bool   RollupUserTeamStats() { return false; };
   virtual bool   RollupTeamStats() { return false; };
};
