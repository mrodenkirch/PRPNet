#pragma once

#include "PrimeStatsUpdater.h"

class SophieGermainStatsUpdater : public PrimeStatsUpdater
{
protected:
   [[nodiscard]] const char* GetGroupingColumnForCandidateGroupStats(void) const override { return "n"; }

   [[nodiscard]] const char* GetInsertSqlForCandidateGroupStats(void) const override
   {
      return "insert into CandidateGroupStats (candidateGroupId, b, n, c) (select distinct candidateGroupId, b, n, c from Candidate)";
   };

   [[nodiscard]] string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) const override;
};
