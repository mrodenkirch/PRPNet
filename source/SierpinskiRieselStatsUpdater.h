#pragma once

#include "PrimeStatsUpdater.h"

class SierpinskiRieselStatsUpdater : public PrimeStatsUpdater
{

public:
   bool  SetSierpinskiRieselPrimeN(char *candidateGroupId, int32_t theN);

protected:
   string GetGroupingColumnForCandidateGroupStats(void) override { return "n"; }

   string GetInsertSqlForCandidateGroupStats(void) override {
      return "insert into CandidateGroupStats (candidateGroupId, k, b, c, d) (select distinct candidateGroupId, k, b, c, d from Candidate)";
   };

   string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) override;
};
