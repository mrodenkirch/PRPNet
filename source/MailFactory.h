#pragma once

#include "defs.h"
#include "server.h"
#include "Mail.h"

class MailFactory
{
public:
   static Mail   *GetInstance(const globals_t * globals, const string &smtpServer, int32_t smtpPort) ;
};
