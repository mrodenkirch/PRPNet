#pragma once

#include "defs.h"
#include "Socket.h"

class MailSocket : public Socket
{
public:
   MailSocket(Log *theLog, string serverName, int32_t portID, string emailID);

   bool     Open(void);

   void     AppendNewLine(void);

private:
   const string     is_ServerName;
   const int32_t    ii_PortID;

   const string     is_EmailID;
};
