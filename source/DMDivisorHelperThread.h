#pragma once

#include "defs.h"
#include "server.h"
#include "HelperThread.h"
#include "HelperSocket.h"
#include "Log.h"
#include "DBInterface.h"

class DMDivisorHelperThread : public HelperThread
{
protected:
   void        AdminAddRanges(void);
   void        ProcessRequest(string theMessage) override;
   void        ExpireWorkunitTest(void);
};
