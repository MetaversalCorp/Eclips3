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

#include <cmath>
#include <cstdio>

using namespace ECLIPS3;

static int s_nPass = 0;
static int s_nFail = 0;

static const int64_t DT_2027 = 1798761600000;   // 2027-01-01 00:00:00 UTC

static void Check (bool bOk, const char* pszName)
{
   if (bOk)
      s_nPass++;
   else
   {
      s_nFail++;
      std::printf ("  FAIL: %s\n", pszName);
   }
}

static bool Near (double dA, double dB)
{
   return std::fabs (dA - dB) <= 1e-15;
}

static void Test_Scales ()
{
   int64_t dtBefore    = 1483228799000;   // 2016-12-31 23:59:59 UTC
   int64_t dtAfter     = 1483228800000;   // 2017-01-01 00:00:00 UTC, a leap second later
   int64_t dtBack      = Dt_From_Tt (Tt_From_Dt (DT_2027));
   int64_t dtBack_Leap = Dt_From_Tt (Tt_From_Dt (dtAfter));

   Check (Tt_From_Dt (DT_J2000) == 0, "J2000.0 is tick 0");
   Check (Tt_From_Dt (DT_2027) == 54530154828, "2027-01-01 matches the exporter");
   Check (dtBack - DT_2027 >= -8  &&  dtBack - DT_2027 <= 8, "tt round trip to the tick");
   Check (Tt_From_Dt (dtAfter) - Tt_From_Dt (dtBefore) == 2 * TICKS_PER_SECOND, "a leap second is a real second");
   Check (dtBack_Leap - dtAfter >= -8  &&  dtBack_Leap - dtAfter <= 8, "after a leap second, back to dt");
   Check (Tm_From_Dt (DT_TM_ORIGIN) == 0, "1601 is tm 0");
   Check (Tm_From_Dt (0) == 745246310400, "1970 in tm");
   Check (Dt_From_Tm (Tm_From_Dt (DT_2027 + 125)) == DT_2027 + 125, "tm round trip on 125 ms");
   Check (Tm_From_Dt (DT_TM_ORIGIN - 1) == -1, "tm floors before 1601");
   Check (Tm_From_Tt (Tt_From_Tm (Tm_From_Dt (DT_2027))) == Tm_From_Dt (DT_2027), "tm through tt");
   Check (Dt_Now () > DT_2027 - 400LL * 86400000, "the clock reads now");
}

static void Test_Civil ()
{
   CIVIL   Civil_2027 = Civil_From_Dt (DT_2027);
   CIVIL   Civil_1969 = Civil_From_Dt (-500);
   CIVIL   Civil_Leap = { 2028, 2, 29, 0, 12, 30, 15, 2500000 };
   CIVIL   Civil_Bad  = { 2027, 2, 29, 0, 0, 0, 0, 0 };
   int64_t dt         = 0;

   Check (Civil_2027.wYear == 2027  &&  Civil_2027.bMonth == 1  &&  Civil_2027.bDay == 1  &&  Civil_2027.bHour == 0, "2027-01-01");
   Check (Civil_2027.bWeekday == 5, "2027-01-01 is a Friday");
   Check (Civil_1969.wYear == 1969  &&  Civil_1969.bMonth == 12  &&  Civil_1969.bDay == 31  &&  Civil_1969.bSecond == 59  &&  Civil_1969.dwFraction == 5000000, "before 1970 floors");
   Check (Civil_1969.bWeekday == 3, "1969-12-31 was a Wednesday");
   Check (Dt_From_Civil (Civil_Leap, dt)  &&  Civil_From_Dt (dt).bDay == 29  &&  Civil_From_Dt (dt).dwFraction == 2500000, "civil round trip");
   Check (!Dt_From_Civil (Civil_Bad, dt), "2027 has no Feb 29");
}

static void Test_Iso ()
{
   int64_t dt = 0;

   Check (Iso_From_Dt (DT_2027) == "2027-01-01T00:00:00Z", "write");
   Check (Iso_From_Dt (DT_2027 - 1) == "2026-12-31T23:59:59Z", "write cuts the fraction");
   Check (Dt_From_Iso ("2027-01-01T00:00:00Z", dt)  &&  dt == DT_2027, "read");
   Check (Dt_From_Iso ("2027-01-01T00:00:00.25Z", dt)  &&  dt == DT_2027 + 250, "read a fraction");
   Check (!Dt_From_Iso ("2027-01-01T00:00:00", dt), "Z is required");
   Check (!Dt_From_Iso ("2027-13-01T00:00:00Z", dt), "month 13 fails");
   Check (!Dt_From_Iso ("2027-01-01T00:00:00Zx", dt), "trailing text fails");
}

static void Test_Phase ()
{
   Check (Near (Phase (16, 0, 64), 0.25), "a quarter turn");
   Check (Near (Phase (-16, 0, 64), 0.75), "negative time wraps forward");
   Check (Near (Phase (16, 8, 64), 0.375), "the origin offsets");
   Check (Near (Phase (16, 0, -64), -0.25), "a retrograde period negates");
   Check (Near (Phase (12345, 678, 0), 0.0), "a zero period is still");
   Check (Near (Phase (464209920000000000 + 116052480000000000, 0, 464209920000000000), 0.25), "exact at a galactic period");
}

int main ()
{
   std::printf ("Chrono tests\n");

   Test_Scales ();
   Test_Civil ();
   Test_Iso ();
   Test_Phase ();

   std::printf ("%d passed, %d failed\n", s_nPass, s_nFail);

   return s_nFail == 0 ? 0 : 1;
}
