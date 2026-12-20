#pragma once

#include "WorkReceiver.h"

class GFNDivisorWorkReceiver : public WorkReceiver
{
public:
   GFNDivisorWorkReceiver(DBInterface* dbInterface, Socket* theSocket, const globals_t* globals,
      string userID, string emailID, string machineID,
      string instanceID, string teamID);

   void  ProcessMessage(string theMessage) override;

protected:
   int32_t  ReceiveWorkUnit(string theMessage) override;

private:
   int32_t  ReceiveWorkUnit(int32_t n, int64_t kMin, int64_t kMax, int64_t testID);

   int32_t  ProcessWorkUnit(int32_t n, int64_t kMin, int64_t kMax, int64_t testID);

   [[nodiscard]] bool     AbandonTest(int32_t n, int64_t kMin, int64_t kMax, int64_t testID) const;

   void     LogResults(int32_t n, int64_t kMin, int64_t kMax, int32_t finds);

   bool     ProcessFind(char* divisor) const;

   char     ic_Program[50];
   char     ic_ProgramVersion[50];
};
