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

#include <Eclips3/Geometry.h>

#include <cmath>

namespace ECLIPS3
{
   /****************************************************************************************************************************
   **                                                      DCYLINDRICAL3                                                      **
   ****************************************************************************************************************************/

   DPOINT3 DCYLINDRICAL3::Point () const
   {
      double  dDistance = std::fabs (dRadius);
      DPOINT3 dp3Result = { dDistance * std::cos (dAzimuth), dDistance * std::sin (dAzimuth), dHeight };

      return dp3Result;
   }

   DQUAT4 DCYLINDRICAL3::Rotation () const
   {
      DQUAT4     dq4Result;
      DDIAGONAL3 dd3Scale;
      double     dSide     = dRadius < 0.0 ? -1.0 : 1.0;
      double     dCos      = std::cos (dAzimuth);
      double     dSin      = std::sin (dAzimuth);
      DVECTOR3   dv3Along  = { -dSin * dSide, dCos * dSide, 0.0 };
      DVECTOR3   dv3Axis   = { 0.0, 0.0, 1.0 };
      DVECTOR3   dv3Out    = { dCos * dSide, dSin * dSide, 0.0 };

      DMATRIX33::Basis (dv3Along, dv3Axis, dv3Out).Decompose (dq4Result, dd3Scale);

      return dq4Result;
   }

   DMATRIX44 DCYLINDRICAL3::Frame () const
   {
      return DMATRIX44::Compose (Point (), Rotation (), DDIAGONAL3::Identity ());
   }

   /****************************************************************************************************************************
   **                                                       DGEOGRAPHIC3                                                      **
   ****************************************************************************************************************************/

   DPOINT3 DGEOGRAPHIC3::Point () const
   {
      double  dDistance     = std::fabs (dRadius);
      double  dCos_Latitude = std::cos (dLatitude);
      DPOINT3 dp3Result     = { dDistance * dCos_Latitude * std::cos (dLongitude), dDistance * dCos_Latitude * std::sin (dLongitude), dDistance * std::sin (dLatitude) };

      return dp3Result;
   }

   DQUAT4 DGEOGRAPHIC3::Rotation () const
   {
      DQUAT4     dq4Result;
      DDIAGONAL3 dd3Scale;
      double     dSide          = dRadius < 0.0 ? -1.0 : 1.0;
      double     dCos_Latitude  = std::cos (dLatitude);
      double     dSin_Latitude  = std::sin (dLatitude);
      double     dCos_Longitude = std::cos (dLongitude);
      double     dSin_Longitude = std::sin (dLongitude);
      DVECTOR3   dv3East        = { -dSin_Longitude * dSide, dCos_Longitude * dSide, 0.0 };
      DVECTOR3   dv3North       = { -dSin_Latitude * dCos_Longitude, -dSin_Latitude * dSin_Longitude, dCos_Latitude };
      DVECTOR3   dv3Up          = { dCos_Latitude * dCos_Longitude * dSide, dCos_Latitude * dSin_Longitude * dSide, dSin_Latitude * dSide };

      DMATRIX33::Basis (dv3East, dv3North, dv3Up).Decompose (dq4Result, dd3Scale);

      return dq4Result;
   }

   DMATRIX44 DGEOGRAPHIC3::Frame () const
   {
      return DMATRIX44::Compose (Point (), Rotation (), DDIAGONAL3::Identity ());
   }

   /****************************************************************************************************************************
   **                                                 DPOINT3 -> coordinates                                                  **
   ****************************************************************************************************************************/

   // The radius is never negative: a point alone cannot say which side it faces.
   DCYLINDRICAL3 DPOINT3::Cylindrical () const
   {
      DCYLINDRICAL3 dc3Result = { std::atan2 (dY, dX), dZ, std::hypot (dX, dY) };

      return dc3Result;
   }

   DGEOGRAPHIC3 DPOINT3::Geographic () const
   {
      DGEOGRAPHIC3 dg3Result = { std::atan2 (dZ, std::hypot (dX, dY)), std::atan2 (dY, dX), Vector ().Length () };

      return dg3Result;
   }
}
