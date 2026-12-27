#include "DivisorServerHelper.h"
#include "SQLStatement.h"

int32_t   DivisorServerHelper::ComputeHoursRemaining()
{
   int64_t  minTime, completedRanges, totalRanges;

   const string divisorTypeName = GetDivisorTypeName();
   const string selectSQL1 = "select min(lastUpdateTime), count(*)" \
      "  from %sDRange";
   const string selectSQL2 = "select count(*)" \
      "  from %sDRange" \
      " where %sDRange.rangeStatus = 2";

   const auto selectStatement1 = new SQLStatement(ip_Log, ip_DBInterface, selectSQL1, divisorTypeName.c_str());
   selectStatement1->BindSelectedColumn(&minTime);
   selectStatement1->BindSelectedColumn(&totalRanges);

   const auto selectStatement2 = new SQLStatement(ip_Log, ip_DBInterface, selectSQL2, divisorTypeName.c_str(), divisorTypeName.c_str());
   selectStatement2->BindSelectedColumn(&completedRanges);

   int64_t hours = 1000000;

   if (selectStatement1->FetchRow(true) && selectStatement2->FetchRow(true))
   {
      if (totalRanges == 0)
         return 0;

      if (completedRanges > 0)
      {
         const int64_t nowTime = time(nullptr);
         hours = ((nowTime - minTime) / completedRanges);
         hours *= (totalRanges - completedRanges);
         hours /= 3600;
      }
   }

   delete selectStatement1;
   delete selectStatement2;

   return static_cast<int32_t>(hours);
}

void  DivisorServerHelper::ExpireTests(const bool canExpire, int32_t delayCount, delay_t* delays)
{
   int32_t  n;
   int64_t  testID;
   int64_t  kMin, kMax;
   char     userID[ID_LENGTH + 1], emailID[ID_LENGTH + 1];
   char     machineID[ID_LENGTH + 1], instanceID[ID_LENGTH + 1];

   const string divisorTypeName = GetDivisorTypeName();
   const string selectSQL = "select " + divisorTypeName + "DRange.n, " + divisorTypeName + "DRange.kMin, " + divisorTypeName + "DRange.kMax," \
      "       " + divisorTypeName + "DRangeTest.TestID," \
      "       " + divisorTypeName + "DRangeTest.UserID, " + divisorTypeName + "DRangeTest.EmailID," \
      "       " + divisorTypeName + "DRangeTest.MachineID," \
      "       " + divisorTypeName + "DRangeTest.InstanceID" \
      "  from " + divisorTypeName + "DRange, " + divisorTypeName + "DRangeTest" \
      " where " + divisorTypeName + "DRange.n = " + divisorTypeName + "DRangeTest.n" \
      "   and " + divisorTypeName + "DRange.kMin = " + divisorTypeName + "DRangeTest.kMin" \
      "   and " + divisorTypeName + "DRange.kMax = " + divisorTypeName + "DRangeTest.kMax" \
      "   and " + divisorTypeName + "DRange.rangeStatus = 1";
   const string deleteSQL = "delete from %sDRangeTest " \
      " where n = ?" \
      "   and kMin = ?" \
      "   and kMax = ?" \
      "   and testId = ?";
   const string updateSQL = "update %sDRange" \
      "   set rangeStatus = 0" \
      " where n = ?" \
      "   and kMin = ?" \
      "   and kMax = ?";

   if (!canExpire)
      return;

   const int64_t currentTime = time(nullptr);

   const auto selectStatement = new SQLStatement(ip_Log, ip_DBInterface, selectSQL);
   selectStatement->BindSelectedColumn(&n);
   selectStatement->BindSelectedColumn(&kMin);
   selectStatement->BindSelectedColumn(&kMax);
   selectStatement->BindSelectedColumn(&testID);
   selectStatement->BindSelectedColumn(userID, ID_LENGTH);
   selectStatement->BindSelectedColumn(emailID, ID_LENGTH);
   selectStatement->BindSelectedColumn(machineID, ID_LENGTH);
   selectStatement->BindSelectedColumn(instanceID, ID_LENGTH);

   const auto updateStatement = new SQLStatement(ip_Log, ip_DBInterface, updateSQL, divisorTypeName.c_str());
   updateStatement->BindInputParameter(n);
   updateStatement->BindInputParameter(kMin);
   updateStatement->BindInputParameter(kMax);

   const auto deleteStatement = new SQLStatement(ip_Log, ip_DBInterface, deleteSQL, divisorTypeName.c_str());
   deleteStatement->BindInputParameter(n);
   deleteStatement->BindInputParameter(kMin);
   deleteStatement->BindInputParameter(kMax);
   deleteStatement->BindInputParameter(testID);

   while (selectStatement->FetchRow(false))
   {
      const int64_t testAge = currentTime - testID;

      if (testAge > delays[0].expireDelay)
      {
         updateStatement->SetInputParameterValue(n, true);
         updateStatement->SetInputParameterValue(kMin);
         updateStatement->SetInputParameterValue(kMax);

         deleteStatement->SetInputParameterValue(n, true);
         deleteStatement->SetInputParameterValue(kMin);
         deleteStatement->SetInputParameterValue(kMax);
         deleteStatement->SetInputParameterValue(testID);

         if (updateStatement->Execute() && deleteStatement->Execute())
         {
            ip_Log->LogMessage("Test %u for %" PRIu64" <= k <= %" PRIu64" for email %s / machine %s / instance %s has expired.",
               n, kMin, kMax, emailID, machineID, instanceID);
            ip_DBInterface->Commit();
         }
         else
            ip_DBInterface->Rollback();
      }
   }

   delete deleteStatement;
   delete updateStatement;
   delete selectStatement;
}
