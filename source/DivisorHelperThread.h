#pragma once

#include "defs.h"
#include "HelperThread.h"

#include "DivisorWorkSender.h"
#include "WorkReceiver.h"

class DivisorHelperThread : public HelperThread
{
protected:
   void           ProcessRequest(string theMessage) override;

   virtual void   AdminAddRanges(void) const = 0;
   void           ExpireWorkunitTest(void) const;

   [[nodiscard]] virtual string GetDivisorTypeName() const = 0;

   [[nodiscard]] virtual WorkReceiver *GetWorkReceiver() const = 0;
   [[nodiscard]] virtual DivisorWorkSender *GetWorkSender() const = 0;
};
