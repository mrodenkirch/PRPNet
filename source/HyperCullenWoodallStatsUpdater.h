#pragma once

#include "PrimeStatsUpdater.h"

class HyperCullenWoodallStatsUpdater : public PrimeStatsUpdater
{
public:
   HyperCullenWoodallStatsUpdater(DBInterface *dbInterface, Log *theLog, const bool needsDoubleCheck) :
      PrimeStatsUpdater(dbInterface, theLog, needsDoubleCheck) {};

protected:
   [[nodiscard]] const char* GetGroupingColumnForCandidateGroupStats(void) const override { return "n"; }

   [[nodiscard]] const char* GetInsertSqlForCandidateGroupStats(void) const override
   {
      return "insert into CandidateGroupStats (candidateGroupId, b, c) (select distinct candidateGroupId, b, c from Candidate)";
   };

   [[nodiscard]] string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) const override;
};
