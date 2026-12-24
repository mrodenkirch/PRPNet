#pragma once

#include "defs.h"
#include "DivisorType.h"

class GFNDivisorType : public virtual DivisorType
{
protected:
   [[nodiscard]] string GetDivisorTypeName() const override { return "GFN"; };
};
