#pragma once

#include "defs.h"
#include "DivisorHelperThread.h"

class GFNDivisorHelperThread : public DivisorHelperThread
{
protected:
   void        AdminAddRanges() const override;

   [[nodiscard]] string GetDivisorTypeName() const override { return "GFN"; }

   [[nodiscard]] WorkReceiver *GetWorkReceiver() const override;
   [[nodiscard]] DivisorWorkSender *GetWorkSender() const override;
};
