#pragma once

#include <utility>

#include "ClientSocket.h"

class PRPClientSocket : public ClientSocket
{
public:
   PRPClientSocket(Log *theLog, string serverName, const int32_t portID, string socketDescription)
      : ClientSocket(theLog, std::move(serverName), portID, std::move(socketDescription)), ii_ServerType(ST_UNKNOWN) {};

   bool     Open(const string& emailID, const string &userID, const string &machineID, const string& instanceID, const string &teamID);

   string   GetServerVersion() { return is_ServerVersion; };

   [[nodiscard]] servertype_t  GetServerType() const { return ii_ServerType; };

private:
   string   is_ServerVersion;
   servertype_t ii_ServerType;
};
