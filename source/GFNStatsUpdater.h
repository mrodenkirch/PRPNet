#pragma once

#include "PrimeStatsUpdater.h"

class GFNStatsUpdater : public PrimeStatsUpdater
{
public:
   GFNStatsUpdater(DBInterface *dbInterface, Log *theLog, const bool needsDoubleCheck) :
      PrimeStatsUpdater(dbInterface, theLog, needsDoubleCheck) {};

protected:
   [[nodiscard]] const char* GetGroupingColumnForCandidateGroupStats(void) const override { return "b"; }

   [[nodiscard]] string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) const override;
};
