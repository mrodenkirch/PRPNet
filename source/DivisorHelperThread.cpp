#include "DivisorHelperThread.h"

#include "DivisorWorkSender.h"
#include "SQLStatement.h"
#include "StatsUpdaterFactory.h"
#include "WorkReceiver.h"

void  DivisorHelperThread::ProcessRequest(const string theMessage)
{
   if (theMessage.starts_with("ADMIN_STATS "))
      if (VerifyAdminPassword(theMessage.substr(12)))
         AdminStatsUpdate(false);

   if (theMessage.starts_with("ADMIN_SERVER_STATS "))
      if (VerifyAdminPassword(theMessage.substr(19)))
         AdminStatsUpdate(false);

   if (theMessage.starts_with("ADMIN_USER_STATS "))
      if (VerifyAdminPassword(theMessage.substr(17)))
         AdminStatsUpdate(true);

   const string rangeCommand = "ADD_" + GetDivisorTypeName() + "_RANGE ";
   if (theMessage.starts_with(rangeCommand))
      if (VerifyAdminPassword(theMessage.substr(rangeCommand.size())))
         AdminAddRanges();

   if (theMessage.starts_with("EXPIRE_WORKUNIT "))
      if (VerifyAdminPassword(theMessage.substr(16)))
         ExpireWorkunitTest();

   if (theMessage.starts_with("GETWORK"))
   {
      DivisorWorkSender* workSender = GetWorkSender();
      workSender->ProcessMessage(theMessage);
      delete workSender;
   }

   if (theMessage.starts_with("RETURNWORK"))
   {
      WorkReceiver* workReceiver = GetWorkReceiver();
      workReceiver->ProcessMessage(theMessage);
      delete workReceiver;
   }
}

void      DivisorHelperThread::ExpireWorkunitTest() const
{
   int32_t n;
   int64_t kMin;

   const string divisorTypeName = GetDivisorTypeName();
   const string deleteSQL = "delete from %sDRangeTest" \
      " where n = ? and kMin = ?" \
      "   and SearchingProgram is null";
   const string updateSQL = "update %sDRange" \
      "   set rangeStatus = 0 " \
      " where n = ? and kMin = ?";

   char* theMessage = ip_Socket->Receive();
   if (!theMessage) return;

   if (sscanf(theMessage, "%d %" PRId64"", &n, &kMin) != 2)
   {
      ip_Socket->Send("Could not parse message %s", theMessage + 7);
      ip_Socket->Send("End of Message");
      return;
   }

   auto sqlStatement = new SQLStatement(ip_Log, ip_DBInterface, deleteSQL, divisorTypeName.c_str());
   sqlStatement->BindInputParameter(n);
   sqlStatement->BindInputParameter(kMin);

   bool success = sqlStatement->Execute();
   const int32_t rows = sqlStatement->GetRowsAffected();

   delete sqlStatement;

   if (success && rows)
   {
      sqlStatement = new SQLStatement(ip_Log, ip_DBInterface, updateSQL, divisorTypeName.c_str());
      sqlStatement->BindInputParameter(n);
      sqlStatement->BindInputParameter(kMin);
      success = sqlStatement->Execute();
      delete sqlStatement;
   }

   if (success)
   {
      if (rows)
      {
         ip_Log->LogMessage("ADMIN:  Test for n=%d and kMin=%" PRId64" was expired", n, kMin);
         ip_Socket->Send("Test for n=%d and kMin=%" PRId64" was expired", n, kMin);
         ip_DBInterface->Commit();
      }
      else
      {
         ip_Socket->Send("Test for n=%d and kMin=%" PRId64" was not found", n, kMin);
         ip_DBInterface->Rollback();
      }
   }
   else
   {
      ip_Socket->Send("Failed to expire test for lower limit %s", theMessage + 7);
      ip_DBInterface->Rollback();
   }

   ip_Socket->Send("End of Message");
}
