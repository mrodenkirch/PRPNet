#pragma once

struct dmdivisor_t
{
   dmdivisor_t *m_NextDMDivisor;
   uint32_t     n;
   uint64_t     k;
   char         s_Divisor[100];
};
