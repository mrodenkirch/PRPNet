#pragma once

#include "PrimeStatsUpdater.h"

class SierpinskiRieselStatsUpdater : public PrimeStatsUpdater
{
public:

public:
   bool  SetSierspinkiRieselPrimeN(char *candidateGroupId, int32_t theN);

private:
   [[nodiscard]] const char* GetGroupingColumnForCandidateGroupStats(void) const { return "n"; }

   [[nodiscard]] const char* GetInsertSqlForCandidateGroupStats(void) const
   {
      return "insert into CandidateGroupStats (candidateGroupId, k, b, c, d) (select distinct candidateGroupId, k, b, c, d from Candidate)";
   };

   [[nodiscard]] string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) const;
};
