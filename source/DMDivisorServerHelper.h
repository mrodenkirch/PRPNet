#pragma once

#include "defs.h"
#include "server.h"
#include "DBInterface.h"
#include "DivisorServerHelper.h"
#include "Log.h"

class DMDivisorServerHelper : public DivisorServerHelper
{
public:
   DMDivisorServerHelper(DBInterface* dbInterface, Log* log) : DivisorServerHelper(dbInterface, log) {};

   DMDivisorServerHelper(DBInterface* dbInterface, globals_t* globals) : DivisorServerHelper(dbInterface, globals) {};

protected:
   string GetDivisorTypeName() override { return "DM"; }
};
