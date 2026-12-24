#pragma once

#include "defs.h"
#include "DivisorHelperThread.h"
#include "DMDivisorType.h"

class DMDivisorHelperThread : public DivisorHelperThread, public virtual DMDivisorType
{
protected:
   void        AdminAddRanges() const override;

   [[nodiscard]] WorkReceiver *GetWorkReceiver() const override;
   [[nodiscard]] DivisorWorkSender *GetWorkSender() const override;
};
