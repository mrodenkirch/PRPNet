/* DBInterface Class header for PRPNet. - (C) Mark Rodenkirch, February 2011
*/

#pragma once

#ifdef WIN32
   #include <windows.h>
#endif

#include <sql.h>
#include <sqlext.h>
#include <sqltypes.h>
#include "defs.h"
#include "Log.h"

#define  MAX_PARAMETERS    400

enum dbvendor_t
{
   DB_UNKNOWN,
   DB_MYSQL,
   DB_POSTGRESQL
};

class DBInterface
{
public:
   DBInterface(Log *theLog, string iniFileName);

   ~DBInterface(void);

   void           ProcessIniFile(string iniFileName);
   int32_t        Initialize(void);
   [[nodiscard]] bool IsConnected(void) const { return ib_connected; };
   void           Disconnect(void);
   int32_t        Connect(int32_t clientID);

   [[nodiscard]] int32_t GetClientID(void) const { return ii_ClientID; };
   void           Commit(void);
   void           Rollback(void);

   [[nodiscard]] SQLHDBC GetConnectionHandle(void) const { return ip_SQLConnectionHandle; };

   [[nodiscard]] dbvendor_t GetDBVendor(void) const { return ii_Vendor; };

private:
   SQLHENV        ip_SQLEnvironmentHandle;
   SQLHDBC        ip_SQLConnectionHandle;
   SQLHSTMT       ip_SQLStatementHandle;
   SQLSMALLINT    ii_SQLBufferSize;
   SQLCHAR       *ic_SQLMessageText;

   bool           ib_initialized;
   bool           ib_connected;
   int32_t        ii_ClientID;
   dbvendor_t     ii_Vendor;

   Log           *ip_Log;

   string         is_DriverName;
   string         is_DSN;
   string         is_ServerIP;
   int32_t        ii_ServerPort;
   string         is_DatabaseName;
   string         is_UserName;
   string         is_Password;

   int32_t        GetSQLErrorAndLog(SQLRETURN returnCode);
};
