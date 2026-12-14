#include "HelperSocket.h"

#include <utility>

HelperSocket::HelperSocket(Log *theLog, const sock_t socketID, string fromAddress, string socketDescription) : Socket(theLog, std::move(socketDescription)), is_FromAddress(std::move(fromAddress))
{
   ib_IsOpen = true;
   ii_SocketID = socketID;
}
