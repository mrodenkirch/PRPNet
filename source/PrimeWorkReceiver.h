#pragma once

#include "WorkReceiver.h"
#include "CandidateTestResult.h"

class PrimeWorkReceiver : public WorkReceiver
{
public:
   PrimeWorkReceiver(DBInterface *dbInterface, Socket *theSocket, const globals_t *globals,
                     string userID, string emailID, string machineID, 
                     string instanceID, string teamID);

   void  ProcessMessage(string theMessage) override;

protected:
   int32_t  ReceiveWorkUnit(string theMessage) override;

private:
   int32_t     ii_TestResults;
   bool        ib_OneKPerInstance;
   
   CandidateTestResult *ip_TestResult[10];

   int32_t     ReceiveWorkUnit(string candidateName, int64_t testID, int32_t genericDecimalLength, string clientVersion);

   int32_t     ProcessWorkUnit(string candidateName, int64_t testID, int32_t genericDecimalLength, string clientVersion);

   [[nodiscard]] bool        CheckDoubleCheck(string candidateName, string residue) const;

   [[nodiscard]] bool        AbandonTest(string candidateName, int64_t testID) const;

   [[nodiscard]] bool        UpdateGroupStats(string candidateName, result_t mainTestResult) const;
  
   [[nodiscard]] bool        BadProgramVersion(string version) const;
};
