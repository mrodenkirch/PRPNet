#pragma once

#include "DivisorHTMLGenerator.h"
#include "DMDivisorServerHelper.h"
#include "DMDivisorType.h"

class DMDivisorHTMLGenerator : public DivisorHTMLGenerator, public virtual DMDivisorType
{
public:
   explicit DMDivisorHTMLGenerator(globals_t* theGlobals) : DivisorHTMLGenerator(theGlobals) {};

protected:
   ServerHelper* GetServerHelper() override { return new DMDivisorServerHelper(ip_DBInterface, ip_Log); }

   string   ConvertToScientificNotation(uint64_t valueInt, uint32_t n) override;
};
