#include <ctime>

#include "DivisorHTMLGenerator.h"
#include "SQLStatement.h"

bool     DivisorHTMLGenerator::SendSpecificPage(const string &thePage)
{
   if (thePage == "divisors.html")
   {
      HeaderPlusLinks("Divisors Found");
      DivisorsFound();
   }
   else if (thePage == "pending_work.html")
   {
      HeaderPlusLinks("Pending Work");
      PendingTests();
   }
   else if (thePage == "all.html")
   {
      HeaderPlusLinks("Status");

      PendingTests();
      ServerStats();
   }
   else
      return false;

   return true;
}

void     DivisorHTMLGenerator::PendingTests()
{
   int32_t     n;
   int64_t     kMin, kMax;
   int64_t     testID;
   char        userID[ID_LENGTH + 1], machineID[ID_LENGTH + 1];
   char        instanceID[ID_LENGTH + 1];

   const string divisorTypeName = GetDivisorTypeName();
   const string theSelect = "select " + divisorTypeName + "DRange.n, " + divisorTypeName + "DRange.kMin, " + divisorTypeName + "DRange.kMax, " \
      "       " + divisorTypeName + "DRangeTest.testID, " + divisorTypeName + "DRangeTest.userID, " \
      "       " + divisorTypeName + "DRangeTest.machineID, " + divisorTypeName + "DRangeTest.instanceID " \
      "  from " + divisorTypeName + "DRange, " + divisorTypeName + "DRangeTest" \
      " where " + divisorTypeName + "DRange.n = " + divisorTypeName + "DRangeTest.n " \
      "   and " + divisorTypeName + "DRange.kMin = " + divisorTypeName + "DRangeTest.kMin " \
      "   and " + divisorTypeName + "DRange.rangeStatus = 1 " \
      "order by " + divisorTypeName + "DRangeTest.testID, " + divisorTypeName + "DRange.n, " + divisorTypeName + "DRange.kMin ";

   const auto sqlStatement = new SQLStatement(ip_Log, ip_DBInterface, theSelect);

   sqlStatement->BindSelectedColumn(&n);
   sqlStatement->BindSelectedColumn(&kMin);
   sqlStatement->BindSelectedColumn(&kMax);
   sqlStatement->BindSelectedColumn(&testID);
   sqlStatement->BindSelectedColumn(userID, ID_LENGTH);
   sqlStatement->BindSelectedColumn(machineID, ID_LENGTH);
   sqlStatement->BindSelectedColumn(instanceID, ID_LENGTH);

   const time_t currentTime = time(nullptr);

   ip_Socket->Send("<article><h2>Pending Work</h2>");

   if (!CheckIfRecordsWereFound(sqlStatement, "No Pending WU\'s"))
      return;

   ip_Socket->Send("<table id=\"pending-tests-table\"><thead><tr>");

   TH_CLMN_HDR("n");
   TH_CLMN_HDR("Min k");
   TH_CLMN_HDR("Max k");
   TH_CLMN_HDR("User");
   TH_CLMN_HDR("Machine");
   TH_CLMN_HDR("Instance");
   TH_CLMN_HDR("Date Assigned");
   TH_CLMN_HDR("Age (hh:mm)");
   TH_CLMN_HDR("Expires (hh:mm)");

   ip_Socket->Send("</tr></thead><tbody>");

   do
   {
      int64_t expireSeconds = testID + ip_Delay[0].expireDelay - static_cast<int64_t>(currentTime);

      if (expireSeconds < 0) expireSeconds = 0;
      const int32_t expireHours = static_cast<int32_t>(expireSeconds / 3600);
      const int32_t expireMinutes = static_cast<int32_t>(expireSeconds - expireHours * 3600) / 60;

      const int32_t seconds = static_cast<int32_t>(currentTime - testID);
      const int32_t hours = seconds / 3600;
      const int32_t minutes = (seconds - hours * 3600) / 60;

      const string kMinStr = ConvertToScientificNotation(kMin, n);
      const string kMaxStr = ConvertToScientificNotation(kMax, n);

      ip_Socket->Send("<tr><th scope=\"row\">%u</th><th scope=\"row\">%s</th><th scope=\"row\">%s</th>",
         n, kMinStr.c_str(), kMaxStr.c_str());

      TD_CHAR(userID);
      TD_CHAR(machineID);
      TD_CHAR(instanceID);
      TD_CHAR(TimeToString(testID).c_str());
      TD_TIME(hours, minutes);
      TD_TIME(expireHours, expireMinutes);

      ip_Socket->Send("</tr>");
   } while (sqlStatement->FetchRow(false));

   ip_Socket->Send("</tbody></table></article>");

   delete sqlStatement;
}

void     DivisorHTMLGenerator::DivisorsFound()
{
   int64_t    dateReported;
   char       divisor[ID_LENGTH + 1], userID[ID_LENGTH + 1];
   char       machineID[ID_LENGTH + 1], instanceID[ID_LENGTH + 1];

   const string divisorTypeName = GetDivisorTypeName();
   const string theSelect = "select divisor, userID, machineID, instanceID, dateReported " \
      "from %sDivisor " \
      "order by divisor";

   const auto sqlStatement = new SQLStatement(ip_Log, ip_DBInterface, theSelect, divisorTypeName.c_str());

   sqlStatement->BindSelectedColumn(divisor, ID_LENGTH);
   sqlStatement->BindSelectedColumn(userID, ID_LENGTH);
   sqlStatement->BindSelectedColumn(machineID, ID_LENGTH);
   sqlStatement->BindSelectedColumn(instanceID, ID_LENGTH);
   sqlStatement->BindSelectedColumn(&dateReported);

   ip_Socket->Send("<article><h2>%s Divisors Found</h2>", divisorTypeName.c_str());

   if (!CheckIfRecordsWereFound(sqlStatement, "No " + divisorTypeName + " divisors found"))
      return;

   ip_Socket->StartBuffering();

   ip_Socket->Send("<table id=\"divisors-table\">");
   TH_CLMN_HDR("Divisor");
   TH_CLMN_HDR("User");
   TH_CLMN_HDR("Machine");
   TH_CLMN_HDR("Instance");
   TH_CLMN_HDR("Date Reported");

   ip_Socket->Send("</tr>");

   do
   {        
      ip_Socket->Send("<tr>");

      TD_CHAR(divisor);
      TD_CHAR(userID);
      TD_CHAR(machineID);
      TD_CHAR(instanceID);
      TD_CHAR(TimeToString(dateReported).c_str());

      ip_Socket->Send("</tr>");

   } while (sqlStatement->FetchRow(false));

   ip_Socket->Send("</tbody></table></article>");

   ip_Socket->SendBuffer();

   delete sqlStatement;
}

void  DivisorHTMLGenerator::ServerStats()
{
   int64_t     kMin, kMax;
   int32_t     n, rangeStatus, divisors;

   const string divisorTypeName = GetDivisorTypeName();
   const string theSelect = "select n, kMin, kMax, rangeStatus, divisors" \
      "  from %sDRange order by n, kMin";

   const auto sqlStatement = new SQLStatement(ip_Log, ip_DBInterface, theSelect, divisorTypeName.c_str());

   sqlStatement->BindSelectedColumn(&n);
   sqlStatement->BindSelectedColumn(&kMin);
   sqlStatement->BindSelectedColumn(&kMax);
   sqlStatement->BindSelectedColumn(&rangeStatus);
   sqlStatement->BindSelectedColumn(&divisors);

   ip_Socket->Send("<article><h2>Server Stats</h2>");

   if (!CheckIfRecordsWereFound(sqlStatement, "No stats found"))
      return;

   ip_Socket->StartBuffering();

   ip_Socket->Send("<article><table id=\"server-stats-table\"><thead><tr>");

   TH_CLMN_HDR("n");
   TH_CLMN_HDR("Min k");
   TH_CLMN_HDR("Max k");
   TH_CLMN_HDR("Status");
   TH_CLMN_HDR("Divisors");

   ip_Socket->Send("</tr></thead><tbody>");

   do
   {
      ip_Socket->Send("<tr class=\"%s\">", (rangeStatus < 2 ? "untested" : "tested"));

      TD_32BIT(n);
      TD_64BIT(kMin);
      TD_64BIT(kMax);
      if (rangeStatus == 0)
         TD_CHAR("to do");
      if (rangeStatus == 1)
         TD_CHAR("in progress");
      if (rangeStatus == 2)
         TD_CHAR("done");
      TD_32BIT(divisors);

      ip_Socket->Send("</tr>");
   } while (sqlStatement->FetchRow(false));

   ip_Socket->Send("</tbody></table></article>");

   ip_Socket->SendBuffer();

   delete sqlStatement;
}

void     DivisorHTMLGenerator::SendLinks()
{
   ip_Socket->Send("<nav class=\"three-track\">");

   ip_Socket->Send("<div><a href=\"server_stats.html\">Server Statistics</a></div>");
   ip_Socket->Send("<div><a href=\"pending_work.html\">Pending Work</a></div>");
   ip_Socket->Send("<div><a href=\"divisors.html\">Found Divisors</a></div>");
   ip_Socket->Send("</nav><div style=\"clear: both;\"></div>");
}
