#pragma once

#include "PrimeStatsUpdater.h"

class CyclotomicStatsUpdater : public PrimeStatsUpdater
{
public:
   CyclotomicStatsUpdater(DBInterface *dbInterface, Log *theLog, const bool needsDoubleCheck) :
      PrimeStatsUpdater(dbInterface, theLog, needsDoubleCheck) {};

protected:
   [[nodiscard]] const char* GetGroupingColumnForCandidateGroupStats(void) const override { return "abs(b)"; }

   [[nodiscard]] const char* GetInsertSqlForCandidateGroupStats(void) const override
   {
      return "insert into CandidateGroupStats (candidateGroupId, k, n) (select distinct candidateGroupId, k, n from Candidate)";
   };

   [[nodiscard]] string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) const override;
};
