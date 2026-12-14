#include "PRPClientSocket.h"

bool     PRPClientSocket::Open(const string& emailID, const string &userID, const string &machineID, const string& instanceID, const string &teamID)
{
   char                 serverVersion[50];

   if (!OpenClientSocket()) {
      return false;
   }

   Send("FROM %s %s %s %s %s %s", PRPNET_VERSION, emailID.c_str(), machineID.c_str(), userID.c_str(), teamID.c_str(), instanceID.c_str());

   // Verify that we have connected to the server
   const char *readBuf = Receive();

   if (!readBuf || memcmp(readBuf, "Connected to server", 19))
   {
      if (readBuf && !memcmp(readBuf, "ERROR", 5))
         ip_Log->LogMessage(readBuf);
      else
         ip_Log->LogMessage("Could not verify connection to %s.  Will try again later.", is_ServerName.c_str());
      Close();
      return false;
   }

   if (sscanf(readBuf, "Connected to server %s %d", serverVersion, reinterpret_cast<int *>(&ii_ServerType)) != 2)
   {
      ip_Log->LogMessage("Could not determine server type for %s.  Will try again later.", is_ServerName.c_str());
      return false;
   }
   
   is_ServerVersion = serverVersion;

   return true;
}
