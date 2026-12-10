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
   **                                                      FCYLINDRICAL3                                                      **
   ****************************************************************************************************************************/

   FPOINT3 FCYLINDRICAL3::Point () const
   {
      float   fDistance = std::fabs (fRadius);
      FPOINT3 fp3Result = { fDistance * std::cos (fAzimuth), fDistance * std::sin (fAzimuth), fHeight };

      return fp3Result;
   }

   FQUAT4 FCYLINDRICAL3::Rotation () const
   {
      FQUAT4     fq4Result;
      FDIAGONAL3 fd3Scale;
      float      fSide     = fRadius < 0.0f ? -1.0f : 1.0f;
      float      fCos      = std::cos (fAzimuth);
      float      fSin      = std::sin (fAzimuth);
      FVECTOR3   fv3Along  = { -fSin * fSide, fCos * fSide, 0.0f };
      FVECTOR3   fv3Axis   = { 0.0f, 0.0f, 1.0f };
      FVECTOR3   fv3Out    = { fCos * fSide, fSin * fSide, 0.0f };

      FMATRIX33::Basis (fv3Along, fv3Axis, fv3Out).Decompose (fq4Result, fd3Scale);

      return fq4Result;
   }

   FMATRIX44 FCYLINDRICAL3::Frame () const
   {
      return FMATRIX44::Compose (Point (), Rotation (), FDIAGONAL3::Identity ());
   }

   /****************************************************************************************************************************
   **                                                       FGEOGRAPHIC3                                                      **
   ****************************************************************************************************************************/

   FPOINT3 FGEOGRAPHIC3::Point () const
   {
      float   fDistance     = std::fabs (fRadius);
      float   fCos_Latitude = std::cos (fLatitude);
      FPOINT3 fp3Result     = { fDistance * fCos_Latitude * std::cos (fLongitude), fDistance * fCos_Latitude * std::sin (fLongitude), fDistance * std::sin (fLatitude) };

      return fp3Result;
   }

   FQUAT4 FGEOGRAPHIC3::Rotation () const
   {
      FQUAT4     fq4Result;
      FDIAGONAL3 fd3Scale;
      float      fSide          = fRadius < 0.0f ? -1.0f : 1.0f;
      float      fCos_Latitude  = std::cos (fLatitude);
      float      fSin_Latitude  = std::sin (fLatitude);
      float      fCos_Longitude = std::cos (fLongitude);
      float      fSin_Longitude = std::sin (fLongitude);
      FVECTOR3   fv3East        = { -fSin_Longitude * fSide, fCos_Longitude * fSide, 0.0f };
      FVECTOR3   fv3North       = { -fSin_Latitude * fCos_Longitude, -fSin_Latitude * fSin_Longitude, fCos_Latitude };
      FVECTOR3   fv3Up          = { fCos_Latitude * fCos_Longitude * fSide, fCos_Latitude * fSin_Longitude * fSide, fSin_Latitude * fSide };

      FMATRIX33::Basis (fv3East, fv3North, fv3Up).Decompose (fq4Result, fd3Scale);

      return fq4Result;
   }

   FMATRIX44 FGEOGRAPHIC3::Frame () const
   {
      return FMATRIX44::Compose (Point (), Rotation (), FDIAGONAL3::Identity ());
   }

   /****************************************************************************************************************************
   **                                                 FPOINT3 -> coordinates                                                  **
   ****************************************************************************************************************************/

   // The radius is never negative: a point alone cannot say which side it faces.
   FCYLINDRICAL3 FPOINT3::Cylindrical () const
   {
      FCYLINDRICAL3 fc3Result = { std::atan2 (fY, fX), fZ, std::hypot (fX, fY) };

      return fc3Result;
   }

   FGEOGRAPHIC3 FPOINT3::Geographic () const
   {
      FGEOGRAPHIC3 fg3Result = { std::atan2 (fZ, std::hypot (fX, fY)), std::atan2 (fY, fX), Vector ().Length () };

      return fg3Result;
   }
}
