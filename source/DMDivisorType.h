#pragma once

#include "defs.h"
#include "DivisorType.h"

class DMDivisorType : public virtual DivisorType
{
protected:
   [[nodiscard]] string GetDivisorTypeName() const override { return "DM"; };
};
