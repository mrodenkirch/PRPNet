#pragma once

#include "defs.h"
#include "Socket.h"

class HelperSocket : public Socket
{
public:
   HelperSocket(Log *theLog, sock_t socketID, string fromAddress, string socketDescription);

   [[nodiscard]] string   GetFromAddress(void) const { return is_FromAddress; };

private:
   const string is_FromAddress;

};
