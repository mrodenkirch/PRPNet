#pragma once

#include "Mail.h"

class PrimeMail : public Mail
{
public:
   PrimeMail(const globals_t * globals, const string &serverName, uint32_t portID);

   void     MailSpecialResults(void) override;

   void     MailLowWorkNotification(int32_t daysLeft) override;

private:
   bool     NotifyUser(const string &toEmailID, const string &candidateName,
                       int64_t testID, double decimalLength);

   void     AppendGFNDivisibilityData(int32_t theB, int64_t theC,
                                      int32_t checkedGFNDivisibility, const string &candidateName,
                                      const string &testedNumber);

};
