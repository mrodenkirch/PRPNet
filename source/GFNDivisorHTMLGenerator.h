#pragma once

#include "DivisorHTMLGenerator.h"
#include "GFNDivisorServerHelper.h"
#include "GFNDivisorType.h"

class GFNDivisorHTMLGenerator : public DivisorHTMLGenerator, public virtual GFNDivisorType
{
public:
   explicit GFNDivisorHTMLGenerator(globals_t* theGlobals) : DivisorHTMLGenerator(theGlobals) {};

protected:
   ServerHelper* GetServerHelper() override { return new GFNDivisorServerHelper(ip_DBInterface, ip_Log); }

   string   ConvertToScientificNotation(uint64_t valueInt, uint32_t n) override;
};
