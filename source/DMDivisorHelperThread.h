#pragma once

#include "defs.h"
#include "DivisorHelperThread.h"

class DMDivisorHelperThread : public DivisorHelperThread
{
protected:
   void        AdminAddRanges() const override;

   [[nodiscard]] string GetDivisorTypeName() const override { return "DM"; }

   [[nodiscard]] WorkReceiver *GetWorkReceiver() const override;
   [[nodiscard]] DivisorWorkSender *GetWorkSender() const override;
};
