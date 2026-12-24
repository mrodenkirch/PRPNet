#pragma once

#include "defs.h"

class DivisorType
{
public:
   virtual ~DivisorType() = default;

protected:
   [[nodiscard]] virtual string GetDivisorTypeName() const = 0;
};
