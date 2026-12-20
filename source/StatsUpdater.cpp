#include "StatsUpdater.h"
#include "SQLStatement.h"

bool  StatsUpdater::RollupAllStats()
{
   if (!RollupUserStats()) return false;
   if (!RollupTeamStats()) return false;
   if (!RollupUserTeamStats()) return false;

   return true;
}
