#pragma once

#include "PrimeStatsUpdater.h"

class GenericStatsUpdater : public PrimeStatsUpdater
{
public:
   bool   InsertCandidate(string candidateName, int64_t theK, int32_t theB, int32_t theN,
                          int64_t theC, int32_t theD, double decimalLength) override;

protected:
   string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) override;

   string GetInsertSqlForCandidateGroupStats(void) override {
      return "insert into CandidateGroupStats (candidateGroupId) (select distinct candidateGroupId from Candidate)";
   };

   bool   UpdateCandidateGroupStats(char* candidateGroupId) override;

   string is_GroupName = "n/a";
};
