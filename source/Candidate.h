#pragma once

#include "Mail.h"
#include "Socket.h"
#include "gfn.h"
#include "DBInterface.h"

struct test_t
{
   uint64_t l_TestID;
   char     s_Program[50];
   char     s_Prover[50];
   char     s_Residue[20];
   char     s_TwinProgram[50];
   char     s_TwinProver[50];
   char     s_TwinResidue[20];
   char     s_EmailID[200];
   char     s_UserID[200];
   char     s_ClientID[200];
   char     s_GeneferROE[100];
   uint32_t i_SearchedForGFNDivisors;
   test_t  *m_Next;
};

#define ERROR_DUPLICATE -10
#define ERROR_INVALID -11

class Candidate
{
public:
   Candidate(Log *theLog, servertype_t serverType, char *name, const char *inputLine, uint32_t needsDoubleCheck);

   Candidate(Log *theLog, servertype_t serverType, uint64_t k, uint32_t b, uint32_t n, int32_t c, uint32_t needsDoubleCheck);

   ~Candidate();

   int32_t  WriteToDB(DBInterface *dbInterface);

   // Indicates if this candidate is active
   bool IsActive() const { return b_IsActive; };

   // Returns the name of the candidate to test
   char    *GetName() { return s_Name; };

   // Returns the length of the candidate to test
   uint32_t GetDecimalLength() const { return i_DecimalLength; };

   // Set the length of the candidate to test, only used for Primorials and Factorials
   // or other forms which require more effort to determine their length
   void     SetDecimalLength(const uint32_t decimalLength) { i_DecimalLength = decimalLength; };

   uint64_t GetK() const { return l_k; };
   uint32_t GetB() const { return i_b; };
   uint32_t GetN() const { return i_n; };
   int32_t  GetC() const { return i_c; };

   // Returns the time of the last update to this candidate
   uint64_t GetLastUpdateTime() const { return l_LastUpdateTime; };

   // The number of PRP tests issued on this candidate
   uint32_t CountOfIssuedTests() const { return i_IssuedTests; };

   // The number of PRP tests completed this candidate
   uint32_t CountOfCompletedTests() const { return i_CompletedTests; };

   // Return a flag indicating if the candidate needs another test
   bool NeedsDoubleCheck() const { return (b_NeedsDoubleCheck && !(b_IsPRP || b_IsPrime)); };

   // Return a flag indicating if the candidate is PRP
   bool IsPRP() const { return b_IsPRP; };

   // Return a flag indicating if the candidate is Prime
   bool IsPrime() const { return b_IsPrime; };

   // Receive work done by a client via the given socket
   int32_t  ReceiveWorkDone(Socket* theSocket, uint64_t testID, bool isBuffered,
                            char* fromEmailID, char* inetAddress,
                            const char* fromUserID, char* fromClientID);

   // Send work to a client via the given socket
   int32_t  SendWorkToDo(Socket *theSocket, const char *clientVersion,
                         char *fromEmailID, char *inetAddress,
                         char *fromUserID, char *fromClientID);

   // Send an email stating that the candidate is PRP
   void     SendPRPFoundEmail(Mail* theMail, const char* toEmailID, bool duplicate);

   // Set this candidate to active
   bool SetActive(uint32_t active);

   // Determine if user/client has already done a test on this number;
   bool TestedByPersonAndClient(const char* emailID, const char* clientID) const;
   bool TestedByPerson(const char* emailID) const;
   bool TestedByClient(const char* clientID) const;

   void     Save(FILE *fPtr);

   // Add test results from a file
   int32_t  AddTest(char *testInfo);

   // Add versions of genefer with a round off error.
   int32_t  AddGeneferROE(char *geneferList);

   // Return an indication if any work has been sent out
   bool HasTest(void) const { return (m_Test == nullptr); }

   uint32_t GetGFNDivisorCount(void) const { return i_GFNDivisors; }

   bool HasPendingTest(void) const;

   void     ExpireOldTests(uint64_t cutoffTime);

   bool HasValidForm(void) const { return b_HasValidForm; };

   uint32_t HadRoundoffError(char *geneferName) const;

   void     SendPendingTestHTML(Socket *theSocket);

private:
   // Add test results given the details
   int32_t  AddTest(uint64_t testID, const char *program, const char *residue,
                    const char *emailID, const char *userID, const char *clientID);

   // Add a GFN divisor to the linked list
   void     AddGFNToList(const char *divisor);

   void     LogCompletedTest(test_t *theTest, char *inetAddress);

   // The type of server
   servertype_t  i_ServerType;

   // Unique name to identify the number
   char     s_Name[50];

   // Indicates if the number is in a valid form and can be activated
   bool     b_HasValidForm;

   uint32_t i_GFNDivisors;

   // The k, b, n, and c values for the number
   uint64_t l_k;
   uint32_t i_b;
   uint32_t i_n;
   int32_t  i_c;

   // An approximate decimal length of the candidate number
   uint32_t i_DecimalLength;

   // This controls whether or not a number is active.
   bool     b_IsActive;

   // This is the last time the Candidate was updated by SendWorkToDone
   // or ReceiveWorkDone
   uint64_t l_LastUpdateTime;

   // A pointer to an instance of the Log class
   Log     *m_Log;

   // The number of entries in m_Test;
   uint32_t i_IssuedTests;

   // The number of completed tests;
   uint32_t i_CompletedTests;

   // Whether or not a double-check is needed
   bool     b_NeedsDoubleCheck;

   // Whether or not the number is PRP
   bool     b_IsPRP;

   // Whether or not the number is Prime
   bool     b_IsPrime;

   // Whether or not the twin is PRP
   bool     b_IsTwinPRP;

   // Whether or not the twin is Prime
   bool     b_IsTwinPrime;

   // This is a linked list of PRP test results.
   test_t   *m_Test;

   // This is a list of GFN divisors
   gfn_t    *m_FirstGFN;
};
