#pragma once

#include "StatsUpdater.h"

class DivisorStatsUpdater : public StatsUpdater
{
public:
   DivisorStatsUpdater(DBInterface *dbInterface, Log *theLog, const bool needsDoubleCheck) :
      StatsUpdater(dbInterface, theLog, needsDoubleCheck) {};

   [[nodiscard]] bool   RollupCandidateGroupStats(bool deleteInsert) const override { return true; };

protected:
   [[nodiscard]] bool   RollupUserStats(void) const override { return false; };
   [[nodiscard]] bool   RollupUserTeamStats(void) const override { return false; };
   [[nodiscard]] bool   RollupTeamStats(void) const override { return false; };
};

