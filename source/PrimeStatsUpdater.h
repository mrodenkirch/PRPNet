#pragma once

#include "StatsUpdater.h"

class PrimeStatsUpdater : public StatsUpdater
{
public:
   PrimeStatsUpdater(DBInterface *dbInterface, Log *theLog, const bool needsDoubleCheck) :
      StatsUpdater(dbInterface, theLog, needsDoubleCheck), ip_CandidateUpdater(nullptr) {};

   ~PrimeStatsUpdater() override { if (ip_CandidateUpdater) delete ip_CandidateUpdater; };

   virtual bool     InsertCandidate(string candidateName, int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD, double decimalLength);

   [[nodiscard]] bool     UpdateStats(string   userID,
                        string   teamID,
                        string   candidateName,
                        double   decimalLength,
                        int32_t  gfnDivisors,
                        int32_t  numberOfTests,
                        int32_t  numberOfPRPs,
                        int32_t  numberOfPrimes) const;

   [[nodiscard]] bool     RollupCandidateGroupStats(bool deleteInsert) const override;

   bool     SetCandidateGroupId(string candidateName, int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD);

protected:
   [[nodiscard]] bool     RollupUserStats(void) const override;
   [[nodiscard]] bool     RollupUserTeamStats(void) const override;
   [[nodiscard]] bool     RollupTeamStats(void) const override;

   int32_t  GetCompletedThru(char* candidateGroupId, int32_t countInGroup, int32_t countUntested, int32_t countDoubleChecked) const;

   int32_t  GetLeadingEdge(char* candidateGroupId, int32_t maxInGroup, int32_t completedThru) const;

   virtual bool     UpdateCandidateGroupStats(char* candidateGroupId) const;

   [[nodiscard]] bool     UpdateUserStats(string   userID,
                            double   decimalLength,
                            int32_t  gfnDivisors,
                            int32_t  numberOfTests,
                            int32_t  numberOfPRPs,
                            int32_t  numberOfPrimes) const;

   [[nodiscard]] bool     UpdateTeamStats(string   teamID,
                            double   decimalLength,
                            int32_t  gfnDivisors,
                            int32_t  numberOfTests,
                            int32_t  numberOfPRPs,
                            int32_t  numberOfPrimes) const;

   [[nodiscard]] bool     UpdateUserTeamStats(string   userID,
                                string   teamID,
                                double   decimalLength,
                                int32_t  gfnDivisors,
                                int32_t  numberOfTests,
                                int32_t  numberOfPRPs,
                                int32_t  numberOfPrimes) const;

   [[nodiscard]] virtual const char* GetGroupingColumnForCandidateGroupStats(void) const { return "n"; };

   [[nodiscard]] virtual const char* GetInsertSqlForCandidateGroupStats(void) const { return ""; };

   [[nodiscard]] virtual string GenerateCandidateGroupId(int64_t theK, int32_t theB, int32_t theN, int64_t theC, int32_t theD) const { return ""; };

private:
   SQLStatement  *ip_CandidateUpdater;
};
