#pragma once

#include "defs.h"
#include "server.h"
#include "DBInterface.h"
#include "DivisorServerHelper.h"
#include "GFNDivisorType.h"
#include "Log.h"

class GFNDivisorServerHelper : public DivisorServerHelper, public virtual GFNDivisorType
{
public:
   GFNDivisorServerHelper(DBInterface* dbInterface, Log* log) : DivisorServerHelper(dbInterface, log) {};

   GFNDivisorServerHelper(DBInterface* dbInterface, globals_t* globals) : DivisorServerHelper(dbInterface, globals) {};
};
