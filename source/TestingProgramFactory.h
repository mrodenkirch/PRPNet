#pragma once

#include "Log.h"
#include "Socket.h"

#include "LLRProgram.h"
#include "PFGWProgram.h"
#include "PhrotProgram.h"
#include "PRSTProgram.h"
#include "GeneferProgram.h"
#include "CycloProgram.h"
#include "GFNDivisorProgram.h"
#include "DMDivisorProgram.h"

class TestingProgramFactory
{
public:
   TestingProgramFactory(Log *theLog, string configFile);

   ~TestingProgramFactory();

   bool     ValidatePrograms();
   void     SendPrograms(Socket *theSocket);

   void     SetNumber(servertype_t serverType, string suffix, string workUnitName,
                      uint64_t theK, uint32_t theB, uint32_t theN, int64_t theC, uint32_t theD);
   
   TestingProgram *GetPRPTestingProgram(servertype_t serverType,
                                        uint64_t theK, uint32_t theB, uint32_t theN, uint32_t theD);

   TestingProgram *GetPrimalityTestingProgram(servertype_t serverType,
                                              uint32_t theB, uint32_t theN, int64_t theC, uint32_t theD);

   LLRProgram        *GetLLRProgram()        { return ip_LLRProgram;        };
   PFGWProgram       *GetPFGWProgram()       { return ip_PFGWProgram;       };
   PhrotProgram      *GetPhrotProgram()      { return ip_PhrotProgram;      };
   GeneferProgram    *GetGeneferProgram()    { return ip_GeneferProgram;    };
   CycloProgram      *GetCycloProgram()      { return ip_CycloProgram;      };
   GFNDivisorProgram *GetGFNDivisorProgram() { return ip_GFNDivisorProgram; };
   DMDivisorProgram  *GetDMDivisorProgram()  { return ip_DMDivisorProgram;  };

private:

   LLRProgram        *ip_LLRProgram;
   PFGWProgram       *ip_PFGWProgram;
   PhrotProgram      *ip_PhrotProgram;
   GeneferProgram    *ip_GeneferProgram;
   CycloProgram      *ip_CycloProgram;
   PRSTProgram       *ip_PRSTProgram;
   GFNDivisorProgram *ip_GFNDivisorProgram;
   DMDivisorProgram  *ip_DMDivisorProgram;
};
