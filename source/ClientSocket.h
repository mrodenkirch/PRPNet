#pragma once

#include <utility>

#include "Socket.h"

class ClientSocket : public Socket
{
public:
   ClientSocket(Log *theLog, string serverName, const int32_t portID, string socketDescription, const bool isMail = false)
      : Socket(theLog, std::move(socketDescription), isMail), is_ServerName(std::move(serverName)), ii_PortID(portID) {};

   [[nodiscard]] string   GetServerName() const { return is_ServerName; };

   [[nodiscard]] int32_t  GetPortID() const { return ii_PortID; }

protected:
   bool     OpenClientSocket();

   const string   is_ServerName;
   const int32_t  ii_PortID;
};
