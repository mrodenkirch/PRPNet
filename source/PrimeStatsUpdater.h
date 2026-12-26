#pragma once

#include "StatsUpdater.h"

class PrimeStatsUpdater : public StatsUpdater
{
public:
   virtual bool     InsertCandidate(string candidateName, int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD, double decimalLength);

   bool     UpdateStats(string   userID,
                        string   teamID,
                        string   candidateName,
                        double   decimalLength,
                        int32_t  gfnDivisors,
                        int32_t  numberOfTests,
                        int32_t  numberOfPRPs,
                        int32_t  numberOfPrimes);

   bool     RollupCandidateGroupStats(bool deleteInsert) override;

   bool     SetCandidateGroupId(string candidateName, int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD);

protected:
   bool     RollupUserStats(void) override;
   bool     RollupUserTeamStats(void) override;
   bool     RollupTeamStats(void) override;

   int32_t  GetCompletedThru(char* candidateGroupId, int32_t countInGroup, int32_t countUntested, int32_t countDoubleChecked);

   int32_t  GetLeadingEdge(char* candidateGroupId, int32_t maxInGroup, int32_t completedThru);

   virtual bool     UpdateCandidateGroupStats(char* candidateGroupId);

   bool     UpdateUserStats(string   userID,
                            double   decimalLength,
                            int32_t  gfnDivisors,
                            int32_t  numberOfTests,
                            int32_t  numberOfPRPs,
                            int32_t  numberOfPrimes);

   bool     UpdateTeamStats(string   teamID,
                            double   decimalLength,
                            int32_t  gfnDivisors,
                            int32_t  numberOfTests,
                            int32_t  numberOfPRPs,
                            int32_t  numberOfPrimes);

   bool     UpdateUserTeamStats(string   userID,
                                string   teamID,
                                double   decimalLength,
                                int32_t  gfnDivisors,
                                int32_t  numberOfTests,
                                int32_t  numberOfPRPs,
                                int32_t  numberOfPrimes);

   [[nodiscard]] virtual const char* GetGroupingColumnForCandidateGroupStats(void) const { return "n"; };

   [[nodiscard]] virtual const char* GetInsertSqlForCandidateGroupStats(void) const { return ""; };

   [[nodiscard]] virtual string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) const { return ""; };
};
