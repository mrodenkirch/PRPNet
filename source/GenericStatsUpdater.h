#pragma once

#include "PrimeStatsUpdater.h"

class GenericStatsUpdater : public PrimeStatsUpdater
{
public:
   GenericStatsUpdater(DBInterface *dbInterface, Log *theLog, const bool needsDoubleCheck) :
      PrimeStatsUpdater(dbInterface, theLog, needsDoubleCheck) {};

   bool   InsertCandidate(string candidateName, int64_t theK, int32_t theB, int32_t theN,
                                               int64_t theC, int32_t theD, double decimalLength) override;

protected:
   [[nodiscard]] const char* GetInsertSqlForCandidateGroupStats(void) const override
   {
      return "insert into CandidateGroupStats (candidateGroupId) (select distinct candidateGroupId from Candidate)";
   };

   [[nodiscard]] string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) const override { return "generic"; };

   bool   UpdateCandidateGroupStats(char* candidateGroupId) const override;

private:
   inline static string is_GroupName = "n/a";
};
