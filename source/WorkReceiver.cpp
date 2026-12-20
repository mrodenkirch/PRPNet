#include "WorkReceiver.h"

#include <utility>
#include "StatsUpdaterFactory.h"

WorkReceiver::WorkReceiver(DBInterface *dbInterface, Socket *theSocket, const globals_t *globals,
                           string userID, string emailID, 
                           string machineID, string instanceID, string teamID)
{
   ip_DBInterface = dbInterface;
   ip_Socket = theSocket;
   ip_Log = globals->p_Log;

   is_UserID = std::move(userID);
   is_EmailID = std::move(emailID);
   is_MachineID = std::move(machineID);
   is_InstanceID = std::move(instanceID);
   is_TeamID = std::move(teamID);

   ii_ServerType = globals->i_ServerType;
   ib_ShowOnWebPage = globals->b_ShowOnWebPage;
   ib_NeedsDoubleCheck = globals->b_NeedsDoubleCheck;
   ib_BriefTestLog = globals->b_BriefTestLog;

   ip_StatsUpdater = StatsUpdaterFactory::GetInstance(ip_DBInterface, ip_Log, ii_ServerType, ib_NeedsDoubleCheck);
}

WorkReceiver::~WorkReceiver()
{
   delete ip_StatsUpdater;
}
