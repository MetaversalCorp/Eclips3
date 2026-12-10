// Copyright 2026 Metaversal Corporation
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <Eclips3/Chrono.h>

#include <chrono>
#include <cstddef>
#include <cstdio>

namespace ECLIPS3
{
   static_assert (sizeof (CIVIL) == 12  &&  offsetof (CIVIL, dwFraction) == 8, "CIVIL must match SNEEZE_ABI_CIVIL");

   // Each leap second since J2000.0, as the Unix second it was inserted before.
   static const int64_t s_anLeap_Unix[] =
   {
      1136073600,   // 2006-01-01
      1230768000,   // 2009-01-01
      1341100800,   // 2012-07-01
      1435708800,   // 2015-07-01
      1483228800,   // 2017-01-01
   };

   static const int64_t DT_PER_DAY = 86400000;

   // Exactly nCount decimal digits, advancing psz past them.
   static bool Digits (const char*& psz, int nCount, int& nValue)
   {
      bool bResult = true;

      nValue = 0;
      for (int i = 0; i < nCount  &&  bResult; i++)
      {
         if (*psz >= '0'  &&  *psz <= '9')
            nValue = nValue * 10 + (*psz++ - '0');
         else
            bResult = false;
      }

      return bResult;
   }

   static bool Literal (const char*& psz, char c)
   {
      bool bResult = (*psz == c);

      if (bResult)
         psz++;

      return bResult;
   }

   static int64_t Floor_Div (int64_t nNumerator, int64_t nDenominator)
   {
      int64_t nQuotient = nNumerator / nDenominator;

      if ((nNumerator % nDenominator != 0)  &&  ((nNumerator < 0) != (nDenominator < 0)))
         nQuotient--;

      return nQuotient;
   }

   // Days since 1970-01-01 for a proleptic Gregorian date, and back (Howard
   // Hinnant's civil-date algorithms; months 1-12).
   static int64_t Days_From_Civil (int64_t nYear, int nMonth, int nDay)
   {
      nYear -= (nMonth <= 2) ? 1 : 0;

      int64_t nEra = Floor_Div (nYear, 400);
      int64_t nYoe = nYear - nEra * 400;
      int64_t nDoy = (153 * (nMonth + (nMonth > 2 ? -3 : 9)) + 2) / 5 + nDay - 1;
      int64_t nDoe = nYoe * 365 + nYoe / 4 - nYoe / 100 + nDoy;

      return nEra * 146097 + nDoe - 719468;
   }

   static void Civil_From_Days (int64_t nDays, int64_t& nYear, int& nMonth, int& nDay)
   {
      nDays += 719468;

      int64_t nEra = Floor_Div (nDays, 146097);
      int64_t nDoe = nDays - nEra * 146097;
      int64_t nYoe = (nDoe - nDoe / 1460 + nDoe / 36524 - nDoe / 146096) / 365;
      int64_t nDoy = nDoe - (365 * nYoe + nYoe / 4 - nYoe / 100);
      int64_t nMp  = (5 * nDoy + 2) / 153;

      nDay   = static_cast<int> (nDoy - (153 * nMp + 2) / 5 + 1);
      nMonth = static_cast<int> (nMp < 10 ? nMp + 3 : nMp - 9);
      nYear  = nYoe + nEra * 400 + (nMonth <= 2 ? 1 : 0);
   }

   // A valid calendar date and time of day, as dt.
   static bool Dt_From_Parts (int64_t nYear, int nMonth, int nDay, int nHour, int nMinute, int nSecond, int64_t nMilli, int64_t& dt)
   {
      bool bResult = false;

      if (nMonth >= 1  &&  nMonth <= 12  &&  nHour >= 0  &&  nHour <= 23  &&  nMinute >= 0  &&  nMinute <= 59  &&  nSecond >= 0  &&  nSecond <= 59  &&  nMilli >= 0  &&  nMilli <= 999)
      {
         int64_t nDays       = Days_From_Civil (nYear, nMonth, nDay);
         int64_t nYear_Back  = 0;
         int     nMonth_Back = 0;
         int     nDay_Back   = 0;

         Civil_From_Days (nDays, nYear_Back, nMonth_Back, nDay_Back);

         if (nMonth_Back == nMonth  &&  nDay_Back == nDay)
         {
            dt      = nDays * DT_PER_DAY + ((nHour * 60LL + nMinute) * 60LL + nSecond) * 1000LL + nMilli;
            bResult = true;
         }
      }

      return bResult;
   }

   int64_t Dt_Now ()
   {
      return std::chrono::duration_cast<std::chrono::milliseconds> (std::chrono::system_clock::now ().time_since_epoch ()).count ();
   }

   // J2000.0 fell at 2000-01-01 11:58:55.816 UTC (TT - UTC was 64.184 s then),
   // and each leap second since is a real second dt skips, so each one passed
   // is added back. Rounds to the nearest tick.
   int64_t Tt_From_Dt (int64_t dt)
   {
      int64_t nLeap = 0;

      for (int64_t nLeap_Unix : s_anLeap_Unix)
      {
         if (dt >= nLeap_Unix * 1000)
            nLeap++;
      }

      return Floor_Div ((dt - DT_J2000 + nLeap * 1000) * TICKS_PER_SECOND + 500, 1000);
   }

   // Tt_From_Dt's inverse, to the millisecond. During a leap second it repeats
   // the second before.
   int64_t Dt_From_Tt (int64_t tt)
   {
      int64_t dtLeap = Floor_Div (tt * 1000, TICKS_PER_SECOND) + DT_J2000;
      int64_t nLeap  = 0;

      for (int64_t nLeap_Unix : s_anLeap_Unix)
      {
         if (dtLeap - (nLeap + 1) * 1000 >= nLeap_Unix * 1000)
            nLeap++;
      }

      return dtLeap - nLeap * 1000;
   }

   // A tick is 15.625 ms, so 8 ticks are 125 ms.
   int64_t Tm_From_Dt (int64_t dt)
   {
      return Floor_Div ((dt - DT_TM_ORIGIN) * 8, 125);
   }

   int64_t Dt_From_Tm (int64_t tm)
   {
      return Floor_Div (tm * 125, 8) + DT_TM_ORIGIN;
   }

   // Through dt, so to the millisecond.
   int64_t Tt_From_Tm (int64_t tm)
   {
      return Tt_From_Dt (Dt_From_Tm (tm));
   }

   int64_t Tm_From_Tt (int64_t tt)
   {
      return Tm_From_Dt (Dt_From_Tt (tt));
   }

   // 1970-01-01 was a Thursday (weekday 4).
   CIVIL Civil_From_Dt (int64_t dt)
   {
      CIVIL   cvResult;
      int64_t nDays    = Floor_Div (dt, DT_PER_DAY);
      int64_t nMilli   = dt - nDays * DT_PER_DAY;
      int64_t nWeekday = (nDays + 4) % 7;
      int64_t nYear    = 0;
      int     nMonth   = 0;
      int     nDay     = 0;

      if (nWeekday < 0)
         nWeekday += 7;

      Civil_From_Days (nDays, nYear, nMonth, nDay);

      cvResult.wYear      = static_cast<int16_t> (nYear);
      cvResult.bMonth     = static_cast<uint8_t> (nMonth);
      cvResult.bDay       = static_cast<uint8_t> (nDay);
      cvResult.bWeekday   = static_cast<uint8_t> (nWeekday);
      cvResult.bHour      = static_cast<uint8_t> (nMilli / 3600000);
      cvResult.bMinute    = static_cast<uint8_t> (nMilli / 60000 % 60);
      cvResult.bSecond    = static_cast<uint8_t> (nMilli / 1000 % 60);
      cvResult.dwFraction = static_cast<uint32_t> (nMilli % 1000 * 10000);

      return cvResult;
   }

   // The weekday is ignored; the fraction is cut to the millisecond.
   bool Dt_From_Civil (const CIVIL& cvTime, int64_t& dt)
   {
      bool bResult = false;

      if (cvTime.dwFraction <= 9999999)
         bResult = Dt_From_Parts (cvTime.wYear, cvTime.bMonth, cvTime.bDay, cvTime.bHour, cvTime.bMinute, cvTime.bSecond, cvTime.dwFraction / 10000, dt);

      return bResult;
   }

   std::string Iso_From_Dt (int64_t dt)
   {
      int64_t nDays   = Floor_Div (dt, DT_PER_DAY);
      int64_t nSecond = (dt - nDays * DT_PER_DAY) / 1000;
      int64_t nYear   = 0;
      int     nMonth  = 0;
      int     nDay    = 0;
      char    szIso[48];

      Civil_From_Days (nDays, nYear, nMonth, nDay);

      std::snprintf (szIso, sizeof (szIso), "%04lld-%02d-%02dT%02d:%02d:%02dZ", static_cast<long long> (nYear), nMonth, nDay, static_cast<int> (nSecond / 3600), static_cast<int> (nSecond / 60 % 60), static_cast<int> (nSecond % 60));

      return std::string (szIso);
   }

   bool Dt_From_Iso (const std::string& sIso, int64_t& dt)
   {
      const char* psz     = sIso.c_str ();
      bool        bResult = false;
      int         nYear   = 0;
      int         nMonth  = 0;
      int         nDay    = 0;
      int         nHour   = 0;
      int         nMinute = 0;
      int         nSecond = 0;

      if (Digits (psz, 4, nYear)  &&  Literal (psz, '-')  &&  Digits (psz, 2, nMonth)  &&  Literal (psz, '-')  &&  Digits (psz, 2, nDay)  &&  Literal (psz, 'T')  &&  Digits (psz, 2, nHour)  &&  Literal (psz, ':')  &&  Digits (psz, 2, nMinute)  &&  Literal (psz, ':')  &&  Digits (psz, 2, nSecond))
      {
         int64_t nMilli = 0;
         int64_t nScale = 100;

         if (Literal (psz, '.'))
         {
            while (*psz >= '0'  &&  *psz <= '9')
            {
               nMilli += (*psz++ - '0') * nScale;
               nScale /= 10;
            }
         }

         if (Literal (psz, 'Z')  &&  *psz == '\0')
            bResult = Dt_From_Parts (nYear, nMonth, nDay, nHour, nMinute, nSecond, nMilli, dt);
      }

      return bResult;
   }

   double Phase (int64_t tt, int64_t dtxOrigin, int64_t dtxPeriod)
   {
      double dResult = 0.0;

      if (dtxPeriod != 0)
      {
         int64_t dtxLength = dtxPeriod < 0 ? -dtxPeriod : dtxPeriod;
         int64_t dtxInto   = (dtxOrigin + tt) % dtxLength;

         if (dtxInto < 0)
            dtxInto += dtxLength;

         dResult = static_cast<double> (dtxInto) / static_cast<double> (dtxLength);

         if (dtxPeriod < 0)
            dResult = -dResult;
      }

      return dResult;
   }
}
