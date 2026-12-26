#pragma once

#include <string>
#include <utility>

#include "WorkSender.h"

class DivisorWorkSender : public WorkSender
{
public:
   DivisorWorkSender(DBInterface* dbInterface, Socket* theSocket, globals_t* globals,
      string userID, string emailID, string machineID,
      string instanceID, string teamID)
      : WorkSender(dbInterface, theSocket, globals, std::move(userID), std::move(emailID), std::move(machineID), std::move(instanceID), std::move(teamID)) {};

   virtual void ProcessMessage(string theMessage) = 0;
};
