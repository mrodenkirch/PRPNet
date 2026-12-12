#pragma once

#include "PrimeStatsUpdater.h"

class HyperCullenWoodallStatsUpdater : public PrimeStatsUpdater
{
protected:
   string GetGroupingColumnForCandidateGroupStats(void) override { return "n"; }

   string GetInsertSqlForCandidateGroupStats(void) override {
      return "insert into CandidateGroupStats (candidateGroupId, b, c) (select distinct candidateGroupId, b, c from Candidate)";
   };

   string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) override;
};
