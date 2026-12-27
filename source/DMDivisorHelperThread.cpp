#include "DMDivisorHelperThread.h"

#include "DMDivisorWorkReceiver.h"
#include "DMDivisorWorkSender.h"
#include "SQLStatement.h"
#include "StatsUpdaterFactory.h"
#include "StatsUpdater.h"

WorkReceiver* DMDivisorHelperThread::GetWorkReceiver() const
{
   return new DMDivisorWorkReceiver(ip_DBInterface, ip_Socket, ip_Globals,
      is_UserID, is_EmailID, is_MachineID, is_InstanceID, is_TeamID);
}

DivisorWorkSender* DMDivisorHelperThread::GetWorkSender() const
{
   return new DMDivisorWorkSender(ip_DBInterface, ip_Socket, ip_Globals,
      is_UserID, is_EmailID, is_MachineID, is_InstanceID, is_TeamID);
}

void      DMDivisorHelperThread::AdminAddRanges() const
{
   const string insertSQL = "insert into DMDRange (n, kMin, kMax) values (?, ?, ?)";
   uint32_t ranges;
   int32_t  n;
   int64_t  kMin, kRangeMin = 0, kRangeMax = 0, rangeSize;

   char* readBuf = ip_Socket->Receive();

   if (!readBuf) return;

   if (sscanf(readBuf, "ADD_DM_RANGE %u %" PRIu64" %u %" PRIu64"", &n, &kMin, &ranges, &rangeSize) != 4)
   {
      ip_Socket->Send("Command not in the correct format", readBuf);
      return;
   }
   const auto insertStatement = new SQLStatement(ip_Log, ip_DBInterface, insertSQL);
   insertStatement->BindInputParameter(n, false);
   insertStatement->BindInputParameter(kRangeMin, false);
   insertStatement->BindInputParameter(kRangeMax, false);

   kRangeMin = kMin;

   uint32_t rangesLeft = ranges;
   while (rangesLeft > 0)
   {
      kRangeMax = kRangeMin + rangeSize;

      if (kRangeMin == 1)
         kRangeMax--;

      insertStatement->SetInputParameterValue(n, true);
      insertStatement->SetInputParameterValue(kRangeMin);
      insertStatement->SetInputParameterValue(kRangeMax);

      if (!insertStatement->Execute())
      {
         ip_DBInterface->Rollback();
         ip_Socket->Send("Server encountered an error upon insert");
         delete insertStatement;
         return;
      }

      // Send keepalive every 256 inserts
      if (!(rangesLeft & 0xff))
         ip_Socket->Send("keepalive");

      kRangeMin = kRangeMax;
      rangesLeft--;
   }

   delete insertStatement;

   const auto suf = new StatsUpdaterFactory();
   StatsUpdater* su = suf->GetInstance(ip_DBInterface, ip_Log, ii_ServerType, ip_Globals->b_NeedsDoubleCheck);

   if (!su->RollupCandidateGroupStats(true))
      ip_DBInterface->Rollback();
   else
      ip_DBInterface->Commit();

   delete su;
   delete suf;

   ip_Socket->Send("Added %d new ranges for %d from %" PRIu64" to %" PRIu64" ", ranges, n, kMin, kRangeMax);
   ip_Socket->Send("End of Message");

   ip_Log->LogMessage("ADMIN:  %d new ranges added through the admin process", ranges);
}
