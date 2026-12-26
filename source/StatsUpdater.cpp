#include "StatsUpdater.h"

bool  StatsUpdater::RollupAllStats(void) const
{
   if (!RollupUserStats()) return false;
   if (!RollupTeamStats()) return false;
   if (!RollupUserTeamStats()) return false;

   return true;
}
