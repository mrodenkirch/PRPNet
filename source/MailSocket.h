#pragma once

#include "defs.h"
#include "ClientSocket.h"

#include <utility>

class MailSocket : public ClientSocket
{
public:
   MailSocket(Log *theLog, string serverName, const int32_t portID, string emailID) :
      ClientSocket(theLog, std::move(serverName), portID, "mail", true),
      is_EmailID(std::move(emailID)) {};

   bool     Open() { return OpenClientSocket(); };

private:
   const string     is_EmailID;
};
