#pragma once

#include "defs.h"
#include "server.h"
#include "HelperThread.h"
#include "HelperSocket.h"
#include "Log.h"
#include "DBInterface.h"

class PrimeHelperThread : public HelperThread
{
public:

protected:
   void        AdminABCFile() const;
   void        AdminFactorFile() const;
   void        ProcessRequest(string theMessage);
   void        ExpireWorkunitTest() const;
   void        DeleteData() const;
};
