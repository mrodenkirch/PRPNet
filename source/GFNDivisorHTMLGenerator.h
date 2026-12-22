#pragma once

#include "DivisorHTMLGenerator.h"
#include "GFNDivisorServerHelper.h"

class GFNDivisorHTMLGenerator : public DivisorHTMLGenerator
{
public:
   explicit GFNDivisorHTMLGenerator(globals_t* theGlobals) : DivisorHTMLGenerator(theGlobals) {};

protected:
   string GetDivisorTypeName() override { return "GFN"; }

   ServerHelper* GetServerHelper() override { return new GFNDivisorServerHelper(ip_DBInterface, ip_Log); }

   string   ConvertToScientificNotation(uint64_t valueInt, uint32_t n) override;
};
