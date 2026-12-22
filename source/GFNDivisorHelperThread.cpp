#include "GFNDivisorHelperThread.h"

#include "GFNDivisorWorkSender.h"
#include "GFNDivisorWorkReceiver.h"
#include "SQLStatement.h"
#include "StatsUpdaterFactory.h"
#include "StatsUpdater.h"

WorkReceiver* GFNDivisorHelperThread::GetWorkReceiver() const
{
   return new GFNDivisorWorkReceiver(ip_DBInterface, ip_Socket, ip_Globals,
      is_UserID, is_EmailID, is_MachineID, is_InstanceID, is_TeamID);
}

DivisorWorkSender* GFNDivisorHelperThread::GetWorkSender() const
{
   return new GFNDivisorWorkSender(ip_DBInterface, ip_Socket, ip_Globals,
      is_UserID, is_EmailID, is_MachineID, is_InstanceID, is_TeamID);
}

void      GFNDivisorHelperThread::AdminAddRanges() const
{
   const string insertSQL = "insert into GFNDRange (n, kMin, kMax) values (?, ?, ?)";
   int32_t  n = 0, nMin, nMax;
   int64_t  kMin, kMax;

   char* readBuf = ip_Socket->Receive();

   if (!readBuf) return;

   if (sscanf(readBuf, "ADD_GFN_RANGE %u %u %" PRIu64" %" PRIu64"", &nMin, &nMax, &kMin, &kMax) != 4)
   {
      ip_Socket->Send("Command not in the correct format", readBuf);
      return;
   }
   const auto insertStatement = new SQLStatement(ip_Log, ip_DBInterface, insertSQL);
   insertStatement->BindInputParameter(n, false);
   insertStatement->BindInputParameter(kMin, false);
   insertStatement->BindInputParameter(kMax, false);

   uint32_t ranges = 0;
   for (n=nMin; n<=nMax; n++)
   {
      insertStatement->SetInputParameterValue(n, true);
      insertStatement->SetInputParameterValue(kMin);
      insertStatement->SetInputParameterValue(kMax);

      if (!insertStatement->Execute())
      {
         ip_DBInterface->Rollback();
         ip_Socket->Send("Server encountered an error upon insert");
         delete insertStatement;
         return;
      }

      // Send keepalive every 256 inserts
      if (!(++ranges & 0xff))
         ip_Socket->Send("keepalive");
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

   ip_Socket->Send("Added %d new ranges for n from %d to %d and k from %" PRIu64" to %" PRIu64" ", 
      ranges, nMin, nMax, kMin, kMax);
   ip_Socket->Send("End of Message");

   ip_Log->LogMessage("ADMIN:  %d new ranges added through the admin process", ranges);
}
