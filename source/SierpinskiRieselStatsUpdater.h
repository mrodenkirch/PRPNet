#pragma once

#include "PrimeStatsUpdater.h"

class SierpinskiRieselStatsUpdater : public PrimeStatsUpdater
{
public:
   SierpinskiRieselStatsUpdater(DBInterface *dbInterface, Log *theLog, const bool needsDoubleCheck) :
      PrimeStatsUpdater(dbInterface, theLog, needsDoubleCheck) {};

   bool  SetSierpinskiRieselPrimeN(char *candidateGroupId, int32_t theN) const;

protected:
   [[nodiscard]] const char* GetGroupingColumnForCandidateGroupStats(void) const override { return "n"; }

   [[nodiscard]] const char* GetInsertSqlForCandidateGroupStats(void) const override
   {
      return "insert into CandidateGroupStats (candidateGroupId, k, b, c, d) (select distinct candidateGroupId, k, b, c, d from Candidate)";
   };

   [[nodiscard]] string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) const override;
};
