#pragma once

#include "defs.h"
#include "DivisorType.h"
#include "HelperThread.h"

#include "DivisorWorkSender.h"
#include "WorkReceiver.h"

class DivisorHelperThread : public HelperThread, public virtual DivisorType
{
protected:
   void           ProcessRequest(string theMessage) override;

   virtual void   AdminAddRanges() const = 0;
   void           ExpireWorkunitTest() const;

   [[nodiscard]] virtual WorkReceiver *GetWorkReceiver() const = 0;
   [[nodiscard]] virtual DivisorWorkSender *GetWorkSender() const = 0;
};
