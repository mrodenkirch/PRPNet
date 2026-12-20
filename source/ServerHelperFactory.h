#pragma once

#include "defs.h"
#include "ServerHelper.h"
#include "DBInterface.h"

class ServerHelperFactory
{
public:
   static ServerHelper   *GetServerHelper(globals_t *globals, DBInterface *dbInterface);
};
