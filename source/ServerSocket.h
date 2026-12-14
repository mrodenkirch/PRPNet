#pragma once

#include "defs.h"
#include "Socket.h"
#include "SharedMemoryItem.h"

class ServerSocket : public Socket
{
public:
   ServerSocket(Log *theLog, const int32_t portID) : Socket(theLog, "server"), ii_PortID(portID) {};

   bool     Open();

   // Listen for a message
   bool     AcceptMessage(sock_t &clientSocketID, string &clientAddress);

private:
   int32_t  ii_PortID;
};
