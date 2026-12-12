#pragma once

#include "PrimeStatsUpdater.h"

class CyclotomicStatsUpdater : public PrimeStatsUpdater
{
protected:
   string GetGroupingColumnForCandidateGroupStats(void) override { return "abs(b)"; }

   string GetInsertSqlForCandidateGroupStats(void) override {
      return "insert into CandidateGroupStats (candidateGroupId, k, n) (select distinct candidateGroupId, k, n from Candidate)";
   };

   string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) override;
};
