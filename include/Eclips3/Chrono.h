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

#ifndef ECLIPS3_CHRONO_H
#define ECLIPS3_CHRONO_H

#include <cstdint>
#include <string>

// Time scales. Every value is an int64_t, and its prefix says which scale:
//
//    dt    milliseconds since 1970-01-01 00:00:00 UTC (Unix time)
//    tm    1/64 s since 1601-01-01 00:00:00 UTC
//    tt    1/64 s of TT since J2000.0 (2000-01-01 12:00:00 TT)
//    dtx   1/64 s, an offset or a period on either tick scale
//
// dt and tm are civil time: every day has 86,400 seconds, so a leap second is
// skipped. tt counts every SI second and is the timeline celestial data is
// stated on; the conversions add back each leap second passed since 2000.
// The leap-second table must be extended when IERS announces one.

namespace ECLIPS3
{
   constexpr int64_t TICKS_PER_SECOND = 64;
   constexpr int64_t DT_J2000         = 946727935816;      // J2000.0 is 2000-01-01 11:58:55.816 UTC
   constexpr int64_t DT_TM_ORIGIN     = -11644473600000;   // 1601-01-01 00:00:00 UTC

   // A calendar breakdown in UTC, proleptic Gregorian, with Windows SYSTEMTIME
   // conventions: full year, month 1-12 (0 is invalid), weekday 0-6 from
   // Sunday. The sub-second is 100 ns units (0 to 9,999,999), the one grain
   // that holds both a millisecond and a 1/64 s exactly. Same layout as the
   // WASM ABI's SNEEZE_ABI_CIVIL. A CIVIL variable's prefix is cv (cvNow).

   struct CIVIL
   {
      int16_t  wYear;
      uint8_t  bMonth;
      uint8_t  bDay;
      uint8_t  bWeekday;
      uint8_t  bHour;
      uint8_t  bMinute;
      uint8_t  bSecond;
      uint32_t dwFraction;
   };

   int64_t     Dt_Now        ();
   int64_t     Tt_From_Dt    (int64_t dt);
   int64_t     Dt_From_Tt    (int64_t tt);
   int64_t     Tm_From_Dt    (int64_t dt);
   int64_t     Dt_From_Tm    (int64_t tm);
   int64_t     Tt_From_Tm    (int64_t tm);
   int64_t     Tm_From_Tt    (int64_t tt);

   CIVIL       Civil_From_Dt (int64_t dt);
   bool        Dt_From_Civil (const CIVIL& cvTime, int64_t& dt);

   // ISO-8601 UTC. Iso_From_Dt writes whole seconds, fixed width
   // ("2027-01-01T00:00:00Z"), so text order is time order. Dt_From_Iso takes
   // that form with an optional fraction ("2027-01-01T00:00:00.250Z"); the
   // trailing Z is required.

   std::string Iso_From_Dt   (int64_t dt);
   bool        Dt_From_Iso   (const std::string& sIso, int64_t& dt);

   // How far into its period a cycle is at tt, in turns: (dtxOrigin + tt) mod
   // |dtxPeriod|, over |dtxPeriod|, taken in whole ticks so it stays exact at
   // any date. 0 to 1, negated for a negative (retrograde) period; 0 when the
   // period is 0.

   double      Phase         (int64_t tt, int64_t dtxOrigin, int64_t dtxPeriod);
}

#endif
