#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "defs.h"
#include "mersenne.h"

#ifdef WIN32
  #include <io.h>
  #include <direct.h>
#endif

#ifdef UNIX
   #include <signal.h>
#endif

#include "Log.h"
#include "PRPClientSocket.h"

#define  RECORDS_PER_CONFIRM  100

// global variables
static char       g_EmailID[200];
static char       g_ServerName[200];
static uint32_t   g_PortID;
static debuglevel_t g_DebugLevel;
static char       g_Password[100];
static uint32_t   g_Quit;
static Log       *g_Log;
static PRPClientSocket *g_Socket;

// procedure declarations
static void     AdminMenu(void);
static bool     OpenAdminSocket(void);
static void     CloseAdminSocket(void);
static char    *PromptForValue(const char *prompt, uint32_t verifyFile);
static uint64_t PromptForIntegerValue(const char* prompt, uint64_t maxAllowedValue);
static bool     VerifyCommand(const char *theCommand);
static void     SendABCFile(const char *abcFileName);
static void     SendFactorFile(const char *factorFileName);
static void     ExpireWorkunit(const char *workunit);
static void     SetQuitting(int a);
static void     PipeInterrupt(int a);
static void     ProcessCommandLine(int count, char *arg[]);
static void     DeleteData(char deleteWhich, char* deleteValue, char deletePrimes);
static void     AddGFNRange(uint32_t nMin, uint32_t nMax, uint64_t kMin, uint64_t kMax);
static void     AddDMRange(uint32_t n, uint64_t kMin, uint32_t rangeCount, uint64_t rangeSize);
static void     Usage(char *exeName);
static bool     ConfirmBatch(int countSent, bool allDone);

void      AdminMenu(void)
{
   int   menuitem = -1;
   char  response[500], *theMessage;
   char  deleteValue[30], deletePrimes[2];
   int32_t  idx;
   uint32_t n, nMin, nMax, rangeCount;
   uint64_t kMin, kMax;

   while (true)
   {
      printf("\nPRPNet Admin menu\n");
      printf("==========\n");
      printf(" 1. Enter new server address (%s)\n", g_ServerName);
      printf(" 2. Enter new server port # (%d)\n", g_PortID);
      printf(" 3. Enter admin password\n");
      if (strlen(g_Password))
      {
         printf(" 4. Add new candidates from ABC file\n");
         printf(" 5. Remove candidates based upon factors file\n");
         printf(" 7. Add GFN Search ranges\n");
         printf(" 8. Add Double-Mersenne Search ranges\n");
         printf("11. Expire work unit\n");
         printf("12. Expire GFN/DM work unit\n");
         printf("21. Delete candidates for k <=\n");
         printf("22. Delete candidates for b <=\n");
         printf("23. Delete candidates for n <=\n");
         printf("91. Recompute user and team statistics\n");
         printf("92. Recompute server statistics\n");
      }
      printf("99. Quit.\n");

      printf("Enter option from menu: ");
      fgets(response, sizeof(response), stdin);
      menuitem = atol(response);

      if (!strlen(g_Password) && menuitem > 3 && menuitem != 99)
         menuitem = 999;

      switch (menuitem)
      {
         case 99:
            return;

         case 1:
            snprintf(g_ServerName, sizeof(g_ServerName), PromptForValue("Enter server address: ", false));
            g_Password[0] = 0;
            break;

         case 2:
            g_PortID = atol(PromptForValue("Enter port number: ", false));
            g_Password[0] = 0;
            break;

         case 3:
            snprintf(g_Password, sizeof(g_Password), PromptForValue("Enter administrator password: ", false));
            break;

         case 4:
            snprintf(response, sizeof(response), PromptForValue("Enter ABC file to be imported: ", true));

            if (strlen(response) && OpenAdminSocket())
            {
               SendABCFile(response);
               CloseAdminSocket();
            }
            break;

         case 5:
            snprintf(response, sizeof(response), PromptForValue("Enter factor file to be applied: ", true));

            if (strlen(response) && OpenAdminSocket())
            {
               SendFactorFile(response);
               CloseAdminSocket();
            }
            break;

         case 7:
            nMin = (uint32_t) PromptForIntegerValue("Enter min N: ", INT32_MAX);
            nMax = (uint32_t)PromptForIntegerValue("Enter max N: ", INT32_MAX);
            kMin = PromptForIntegerValue("Enter min K: ", INT64_MAX);
            kMax = PromptForIntegerValue("Enter max K: ", INT64_MAX);

            if (nMin > nMax)
            {
               printf("Error: min N > max N\n");
               break;
            }

            if (kMin > kMax)
            {
               printf("Error: min K > max K\n");
               break;
            }

            if (OpenAdminSocket())
            {
               AddGFNRange(nMin, nMax, kMin, kMax);
               CloseAdminSocket();
            }
            break;

         case 8:
            n = (uint32_t) PromptForIntegerValue("Enter N: ", INT32_MAX);
            kMin = PromptForIntegerValue("Enter min K: ", INT64_MAX);
            rangeCount = (uint32_t) PromptForIntegerValue("Enter number of ranges: ", INT32_MAX);

            for (idx=0; ; idx++)
            {
               if (n == dmdList[idx].n)
                  break;

               if (dmdList[idx].n == 0)
               {
                  printf("Error:  specified n is not supported\n");
                  break;
               }
            }

            if (kMin != 1 && kMin % dmdList[idx].rangeSize != 0)
            {
               printf("Error: min K must be divisible by %" PRId64"\n", dmdList[idx].rangeSize);
               break;
            }

            if (OpenAdminSocket())
            {
               AddDMRange(n, kMin, rangeCount, dmdList[idx].rangeSize);
               CloseAdminSocket();
            }
            break;

         case 11:
            snprintf(response, sizeof(response), PromptForValue("Enter candidate to expire: ", false));

            if (strlen(response) && OpenAdminSocket())
            {
               ExpireWorkunit(response);
               CloseAdminSocket();
            }
            break;

         case 12:
            n = (uint32_t)PromptForIntegerValue("Enter N: ", INT32_MAX);
            kMin = PromptForIntegerValue("Enter K: ", INT64_MAX);

            snprintf(response, sizeof(response), "%u %" PRIu64"", n, kMin);

            if (OpenAdminSocket())
            {
               ExpireWorkunit(response);
               CloseAdminSocket();
            }
            break;

         case 21:
            snprintf(deleteValue, sizeof(deleteValue), PromptForValue("Enter k for which all candidates less than or equal will be deleted: ", false));

            if (strlen(deleteValue))
            {
               snprintf(deletePrimes, sizeof(deletePrimes), PromptForValue("Also delete primes (y/n): ", false));

               if (strlen(deletePrimes)) {
                  DeleteData('k', deleteValue, *deletePrimes);
                  CloseAdminSocket();
               }
            }
            break;

         case 22:
            snprintf(deleteValue, sizeof(deleteValue), PromptForValue("Enter b for which all candidates less than or equal will be deleted: ", false));

            if (strlen(deleteValue))
            {
               snprintf(deletePrimes, sizeof(deletePrimes), PromptForValue("Also delete primes (y/n): ", false));

               if (strlen(deletePrimes)) {
                  DeleteData('b', deleteValue, *deletePrimes);
                  CloseAdminSocket();
               }
            }
            break;

         case 23:
            snprintf(deleteValue, sizeof(deleteValue), PromptForValue("Enter n for which all candidates less than or equal will be deleted: ", false));

            if (strlen(deleteValue))
            {
               snprintf(deletePrimes, sizeof(deletePrimes), PromptForValue("Also delete primes (y/n): ", false));

               if (strlen(deletePrimes)) {
                  DeleteData('n', deleteValue, *deletePrimes);
                  CloseAdminSocket();
               }
            }
            break;

         case 91:
            if (OpenAdminSocket())
            {
               VerifyCommand("ADMIN_USER_STATS");
               theMessage = g_Socket->Receive(120);
               if (theMessage)
                  printf("%s\n", theMessage);
               CloseAdminSocket();
            }
            break;

         case 92:
            if (OpenAdminSocket())
            {
               VerifyCommand("ADMIN_SERVER_STATS");
               theMessage = g_Socket->Receive(120);
               if (theMessage)
                  printf("%s\n", theMessage);
               CloseAdminSocket();
            }
            break;

         default:
            printf("Invalid choice\n");
      }
   }

   CloseAdminSocket();
}

uint64_t PromptForIntegerValue(const char *prompt, const uint64_t maxAllowedValue)
{
   static char response[200];
   uint64_t value = 0;

   while (value == 0)
   {
      printf("%s", prompt);

      fgets(response, sizeof(response), stdin);

      StripCRLF(response);

      value = atoll(response);

      if (value == 0)
         printf("Value is not an integer\n");

      if (value > maxAllowedValue)
         printf("max allowed value is %" PRIu64"\n", maxAllowedValue);
   }

   return value;
}

char* PromptForValue(const char* prompt, const uint32_t verifyFile)
{
   static char response[200];
   char  readBuf[500];
   FILE* fPtr;

   printf("%s", prompt);

   fgets(response, sizeof(response), stdin);

   StripCRLF(response);

   if (!verifyFile)
      return response;

   // Do a lot of pre-validation so that the client doesn't send garbage data to the server
   // The server will re-validate, but this will help reduce wasted bandwidth in case the
   // file is unusable.
   if ((fPtr = fopen(response, "r")) == nullptr)
   {
      printf("File [%s] could not be opened.\n", response);
      response[0] = 0;
      return response;
   }

   if (fgets(readBuf, BUFFER_SIZE, fPtr) == nullptr)
   {
      printf("File [%s] is empty.\n", response);
      response[0] = 0;
   }

   fclose(fPtr);
   return response;
}

bool     OpenAdminSocket(void)
{
   const string userID = "admin_user";
   const string machineID = "admin_machine";
   const string instanceID = "admin_instance";
   const string teamID = "admin_team";

   g_Socket = new PRPClientSocket(g_Log, g_ServerName, g_PortID, "admin");

   if (g_Socket->Open(g_EmailID, userID, machineID, instanceID, teamID))
      return true;

   g_Log->LogMessage("Error opening socket");
   delete g_Socket;
   g_Socket = nullptr;

   return false;
}

void      CloseAdminSocket(void)
{
   if (!g_Socket)
      return;

   g_Socket->Close();

   delete g_Socket;
   g_Socket = nullptr;
}

bool     VerifyCommand(const char *theCommand)
{
   bool     verified;

   // Send the command along with the password
   g_Socket->Send("%s %s", theCommand, g_Password);

   // Don't go any further if the password is not accepted
   char *theMessage = g_Socket->Receive();

   if (!theMessage)
      return false;

   if (memcmp(theMessage, "OK:", 3))
   {
      printf("%s", theMessage);
      verified = false;
   }
   else
      verified = true;

   return verified;
}

void  SendABCFile(const char *abcFileName)
{
   char        readBuf[BUFFER_SIZE];
   bool        successful = true;

   if (!VerifyCommand("ADMIN_ABC"))
      return;

   FILE *fPtr = fopen(abcFileName, "r");

   if (fgets(readBuf, BUFFER_SIZE, fPtr) == nullptr)
   {
      g_Socket->Send("End of File");
      fclose(fPtr);
      return;
   }

   if (memcmp(readBuf, "ABC ", 4) && memcmp(readBuf, "ABCD ", 5))
      g_Socket->Send("generic");

   StripCRLF(readBuf);
   g_Socket->Send(readBuf);

   // This tells us if the ABC can be used with the server
   // If it can't, then stop here and avoid wasting bandwidth
   char *theMessage = g_Socket->Receive();
   if (!theMessage)
   {
      printf("The server didn't respond\n");
      fclose(fPtr);
      return;
   }

   if (memcmp(theMessage, "OK:", 3))
   {
      printf("%s\n", theMessage);
      fclose(fPtr);
      return;
   }

   theMessage = nullptr;
   int32_t countSent = 0;
   g_Socket->StartBuffering();

   // Send the entire file and have the server parse it
   while (fgets(readBuf, BUFFER_SIZE, fPtr) != nullptr)
   {
      if (countSent && countSent % RECORDS_PER_CONFIRM == 0)
      {
         successful = ConfirmBatch(countSent, false);
         if (!successful)
            break;
      }

      countSent++;
      StripCRLF(readBuf);
      g_Socket->Send(readBuf);
   }

   fclose(fPtr);

   if (successful)
      successful = ConfirmBatch(countSent, true);

   if (!successful)
      g_Log->LogMessage("Sent %d, some might not have been processed     ", countSent);
}

bool  ConfirmBatch(const int countSent, const bool allDone)
{
   char   expectedMessage[100];
   bool   successful = false;

   snprintf(expectedMessage, 100, "processed %d records", countSent);

   printf(" sent %d, server has processed %d      \r", countSent, countSent - RECORDS_PER_CONFIRM);
   fflush(stdout);

   g_Socket->Send("sent %d records", countSent);
   if (allDone)
      g_Socket->Send("End of File");

   g_Socket->SendBuffer();
   g_Socket->StartBuffering();

   const char *theMessage = g_Socket->Receive(120);
   while (theMessage != nullptr)
   {
      if (!strcmp(theMessage, expectedMessage) || !memcmp(theMessage, "processed", 9))
      {
         successful = true;
         break;
      }

      if (memcmp(theMessage, "keepalive", 9))
         g_Log->LogMessage(theMessage);

      theMessage = g_Socket->Receive(120);
   }

   if (successful && allDone)
   {
      theMessage = g_Socket->Receive(120);
      while (theMessage)
      {
         if (!memcmp(theMessage, "End of Message", 14))
            break;

         if (memcmp(theMessage, "keepalive", 9))
            g_Log->LogMessage(theMessage);

         theMessage = g_Socket->Receive(120);
      }
   }

   return successful;
}

void  SendFactorFile(const char *factorFileName)
{
   char        readBuf[BUFFER_SIZE];
   int32_t     endLoop = false;
   bool        haveError = false;

   if (!VerifyCommand("ADMIN_FACTOR"))
      return;

   FILE *fPtr = fopen(factorFileName, "r");

   const char *theMessage = nullptr;
   int32_t countSent = 0;
   g_Socket->StartBuffering();

   // Send the entire file and have the server parse it
   while (fgets(readBuf, BUFFER_SIZE, fPtr) != nullptr)
   {
      if (countSent && countSent % RECORDS_PER_CONFIRM == 0)
      {
         printf(" sent %d, server has processed %d      \r", countSent, countSent - RECORDS_PER_CONFIRM);
         fflush(stdout);
         g_Socket->Send("sent %d records", countSent);
         g_Socket->SendBuffer();
         g_Socket->StartBuffering();

         theMessage = g_Socket->Receive(120);
         while (theMessage)
         {
            // If the factor was not processed then print the message from the server
            if (!memcmp(theMessage, "processed", 9))
               break;

            if (!memcmp(theMessage, "ERROR", 5))
               g_Log->LogMessage(theMessage);

            theMessage = g_Socket->Receive(120);
         }
      }

      countSent++;
      StripCRLF(readBuf);
      g_Socket->Send(readBuf);
   }

   fclose(fPtr);

   if (!haveError)
   {
      g_Socket->Send("sent %d records", countSent);
      g_Socket->Send("End of File");
      g_Socket->SendBuffer();
   }

   theMessage = g_Socket->Receive(1200);
   while (theMessage && !endLoop)
   {
      if (!memcmp(theMessage, "End of Message", 14))
         endLoop = true;
      else if (!memcmp(theMessage, "processed", 9))
         printf(" Sent %d, all have been processed     \n", countSent);
      else
         if (memcmp(theMessage, "keepalive", 9))
            g_Log->LogMessage(theMessage);

      if (!endLoop)
         theMessage = g_Socket->Receive(30);
   }
}

void  ExpireWorkunit(const char *workunit)
{
   int32_t     endLoop = false;

   if (!VerifyCommand("EXPIRE_WORKUNIT"))
      return;

   g_Socket->Send("EXPIRE %s", workunit);

   const char *theMessage = g_Socket->Receive(120);
   while (theMessage && !endLoop)
   {
      if (!memcmp(theMessage, "End of Message", 14))
         endLoop = true;
      else
         if (memcmp(theMessage, "keepalive", 9))
            g_Log->LogMessage(theMessage);

      if (!endLoop)
         theMessage = g_Socket->Receive(30);
   }
}

void  DeleteData(const char deleteWhich, char* deleteValue, const char deletePrimes)
{
   int32_t     endLoop = false;

   if (!VerifyCommand("DELETE_DATA"))
      return;

   g_Socket->Send("DELETE %c %s %c", deleteWhich, deleteValue, deletePrimes);

   const char *theMessage = g_Socket->Receive(120);
   while (theMessage && !endLoop)
   {
      if (!memcmp(theMessage, "End of Message", 14))
         endLoop = true;
      else
         if (memcmp(theMessage, "keepalive", 9))
            g_Log->LogMessage(theMessage);

      if (!endLoop)
         theMessage = g_Socket->Receive(30);
   }
}

void  AddGFNRange(const uint32_t nMin, const uint32_t nMax, const uint64_t kMin, const uint64_t kMax)
{
   int32_t     endLoop = false;

   if (!VerifyCommand("ADD_GFN_RANGE"))
      return;

   g_Socket->Send("ADD_GFN_RANGE %u %u %" PRIu64" %" PRIu64"", nMin, nMax, kMin, kMax);

   const char *theMessage = g_Socket->Receive(120);
   while (theMessage && !endLoop)
   {
      if (!memcmp(theMessage, "End of Message", 14))
         endLoop = true;
      else
         if (memcmp(theMessage, "keepalive", 9))
            g_Log->LogMessage(theMessage);

      if (!endLoop)
         theMessage = g_Socket->Receive(30);
   }

}

void  AddDMRange(const uint32_t n, const uint64_t kMin, const uint32_t rangeCount, const uint64_t rangeSize)
{
   int32_t     endLoop = false;

   if (!VerifyCommand("ADD_DM_RANGE"))
      return;

   g_Socket->Send("ADD_DM_RANGE %u %" PRIu64" %u %" PRIu64"" , n, kMin, rangeCount, rangeSize);

   const char *theMessage = g_Socket->Receive(120);
   while (theMessage && !endLoop)
   {
      if (!memcmp(theMessage, "End of Message", 14))
         endLoop = true;
      else
         if (memcmp(theMessage, "keepalive", 9))
            g_Log->LogMessage(theMessage);

      if (!endLoop)
         theMessage = g_Socket->Receive(30);
   }
}

void  PipeInterrupt(const int a)
{
   g_Log->LogMessage("Pipe Interrupt with code %ld.  Processing will continue", a);
}

void SetQuitting(int a)
{
   g_Log->LogMessage("Accepted force quit.  Waiting to close sockets before exiting");
   g_Quit = 1;
}

int main(const int argc, char *argv[])
{
   char     logFile[200];

#if defined (_MSC_VER) && defined (MEMLEAK)
	_CrtMemState mem_dbg1, mem_dbg2, mem_dbg3;
   HANDLE hLogFile;
   int    deleteIt;

   hLogFile = CreateFile("prpadmin_memleak.txt", GENERIC_WRITE, 
      FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS,
      FILE_ATTRIBUTE_NORMAL, nullptr);

   _CrtSetReportMode( _CRT_WARN, _CRTDBG_MODE_FILE);
   _CrtSetReportFile( _CRT_WARN, hLogFile);
   _CrtSetReportMode( _CRT_ERROR, _CRTDBG_MODE_FILE );
   _CrtSetReportFile( _CRT_ERROR, hLogFile );
   _CrtSetReportMode( _CRT_ASSERT, _CRTDBG_MODE_FILE );
   _CrtSetReportFile( _CRT_ASSERT, hLogFile );

   // Store a memory checkpoint in the s1 memory-state structure
   _CrtMemCheckpoint( &mem_dbg1 );

   // Get the current state of the flag
   int tmpFlag = _CrtSetDbgFlag( _CRTDBG_REPORT_FLAG );
   // Turn Off (AND) - DO NOT Enable debug heap allocations and use of memory block type identifiers such as _CLIENT_BLOCK
   //tmpFlag &= ~_CRTDBG_ALLOC_MEM_DF;
   tmpFlag |= _CRTDBG_ALLOC_MEM_DF;

   // Turn Off (AND) - prevent _CrtCheckMemory from being called at every allocation request.  _CurCheckMemory must be called explicitly
   tmpFlag &= ~_CRTDBG_CHECK_ALWAYS_DF;
   //tmpFlag |= _CRTDBG_CHECK_ALWAYS_DF;

   // Turn Off (AND) - Do NOT include __CRT_BLOCK types in leak detection and memory state differences
   tmpFlag &= ~_CRTDBG_CHECK_CRT_DF;
   //tmpFlag |= _CRTDBG_CHECK_CRT_DF;

   // Turn Off (AND) - DO NOT Keep freed memory blocks in the heap's linked list and mark them as freed
   tmpFlag &= ~_CRTDBG_DELAY_FREE_MEM_DF;

   // Turn Off (AND) - Do NOT perform leak check at end of program run.
   //tmpFlag &= ~_CRTDBG_LEAK_CHECK_DF;
   tmpFlag |= _CRTDBG_LEAK_CHECK_DF;

   // Set the new state for the flag
   _CrtSetDbgFlag( tmpFlag );
#endif

   snprintf(logFile, 200, "prpadmin.log");

   // Set default values for the global variables
   strcpy(g_EmailID, "PRPNet_Admin_user@");
   strcpy(g_ServerName, "localhost");
   g_PortID = 7100;
   g_DebugLevel = DEBUG_NONE;
   g_Quit = 0;
   g_Password[0] = 0;

   // Get override values from the command line
   ProcessCommandLine(argc, argv);

   g_Log = new Log(10000000, logFile, g_DebugLevel, true);

   if (strlen(g_EmailID) == 0)
   {
      g_Log->LogMessage("An email address must be configured with -e.");
      exit(-1);
   }

   g_Log->LogMessage("PRPnet Admin application v%s started.", PRPNET_VERSION);
   g_Log->LogMessage("Configured to connect to %s:%ld", g_ServerName, g_PortID);

#ifdef UNIX
   signal(SIGHUP, SIG_IGN);
   signal(SIGINT, SetQuitting);
   signal(SIGQUIT, SetQuitting);
   signal(SIGTERM, SetQuitting);
   signal(SIGPIPE, PipeInterrupt);
#else
   // This has to be done before anything is done with sockets
   WSADATA  wsaData;
   WSAStartup(MAKEWORD(1,1), &wsaData);
#endif

   AdminMenu();

   CloseAdminSocket();

   delete g_Log;

#if defined (_MSC_VER) && defined (MEMLEAK)
   _CrtMemCheckpoint( &mem_dbg2 );
   if ( _CrtMemDifference( &mem_dbg3, &mem_dbg1, &mem_dbg2 ) )
   {
      _RPT0(_CRT_WARN, "\nDump the changes that occurred between two memory checkpoints\n");
      _CrtMemDumpStatistics( &mem_dbg3 );
      _CrtDumpMemoryLeaks( );
      deleteIt = false;
   }
   else
      deleteIt = true;
   CloseHandle(hLogFile);

   if (deleteIt)
      unlink("prpadmin_memleak.txt");
#endif

   return 0;
}

// Parse the command line to get any overrides of the default values
void  ProcessCommandLine(const int count, char *arg[])
{
   int   i = 1;

   while (i < count)
   {
      if (!strcmp(arg[i],"-p"))
      {
         g_PortID = atol(arg[i+1]);
         i++;
      }
      else if (!strcmp(arg[i],"-s"))
      {
         strcpy(g_ServerName, arg[i+1]);
         i++;
      }
      else if (!strcmp(arg[i],"-e"))
      {
         strcpy(g_EmailID, arg[i+1]);
         i++;
      }
      else if (!strcmp(arg[i],"-a"))
      {
         strcpy(g_Password, arg[i+1]);
         i++;
      }
      else if (!strcmp(arg[i], "-debug"))
         g_DebugLevel = DEBUG_ALL;
      else
      {
         Usage(arg[0]);
         exit(0);
      }

      i++;
   }
}

void  Usage(char *exeName)
{
   printf("Usage: %s [-s addr] [-p port#] [-a pwd] [-e email]\n", exeName);
   printf("    -s addr    Specify address of server to connect to.\n");
   printf("    -p port #  Specify port number to connect to.\n");
   printf("    -a pwd     Specify server admin password.\n");
   printf("    -e email   Specify email address to provide to server.\n");
}
