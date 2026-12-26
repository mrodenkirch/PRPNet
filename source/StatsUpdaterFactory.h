#pragma once

#include "defs.h"
#include "StatsUpdater.h"
#include "DBInterface.h"
#include "Log.h"

class StatsUpdaterFactory
{
public:
   StatsUpdaterFactory(void) = default;

   static StatsUpdater   *GetInstance(DBInterface *dbInterface, Log *theLog, servertype_t serverType, bool needsDoubleCheck);
};
