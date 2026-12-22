#pragma once

#include "DivisorHTMLGenerator.h"
#include "DMDivisorServerHelper.h"

class DMDivisorHTMLGenerator : public DivisorHTMLGenerator
{
public:
   explicit DMDivisorHTMLGenerator(globals_t* theGlobals) : DivisorHTMLGenerator(theGlobals) {};

protected:
   string GetDivisorTypeName() override { return "DM"; }

   ServerHelper* GetServerHelper() override { return new DMDivisorServerHelper(ip_DBInterface, ip_Log); }

   string   ConvertToScientificNotation(uint64_t valueInt, uint32_t n) override;
};
