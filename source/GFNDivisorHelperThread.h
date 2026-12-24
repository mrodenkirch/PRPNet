#pragma once

#include "defs.h"
#include "DivisorHelperThread.h"
#include "GFNDivisorType.h"

class GFNDivisorHelperThread : public DivisorHelperThread, public virtual GFNDivisorType
{
protected:
   void        AdminAddRanges() const override;

   [[nodiscard]] WorkReceiver *GetWorkReceiver() const override;
   [[nodiscard]] DivisorWorkSender *GetWorkSender() const override;
};
