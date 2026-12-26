#pragma once

#include "defs.h"
#include "DBInterface.h"
#include "SQLStatement.h"
#include "Log.h"

class StatsUpdater
{
public:
   StatsUpdater(DBInterface *dbInterface, Log *theLog, const bool needsDoubleCheck) :
      ib_NeedsDoubleCheck(needsDoubleCheck), ip_DBInterface(dbInterface), ip_Log(theLog), ip_CandidateLoader(nullptr) {};

   virtual ~StatsUpdater() { if (ip_CandidateLoader) delete ip_CandidateLoader; };

   [[nodiscard]] bool     RollupAllStats(void) const;

   [[nodiscard]] virtual bool   RollupCandidateGroupStats(bool deleteInsert) const { return false; };

protected:
   const bool           ib_NeedsDoubleCheck;
   DBInterface  * const ip_DBInterface;
   Log          * const ip_Log;
   SQLStatement *       ip_CandidateLoader;

   [[nodiscard]] virtual bool   RollupUserStats(void) const { return false; };
   [[nodiscard]] virtual bool   RollupUserTeamStats(void) const { return false; };
   [[nodiscard]] virtual bool   RollupTeamStats(void) const { return false; };
};
