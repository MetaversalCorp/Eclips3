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
#include <type_traits>

namespace ECLIPS3
{
   static_assert (sizeof (FLOAT2) == 2 * sizeof (float), "FLOAT2 must be layout-compatible with float[2]");
   static_assert (sizeof (FLOAT3) == 3 * sizeof (float), "FLOAT3 must be layout-compatible with float[3]");
   static_assert (sizeof (FLOAT4) == 4 * sizeof (float), "FLOAT4 must be layout-compatible with float[4]");
   static_assert (sizeof (FPOINT2) == 2 * sizeof (float), "FPOINT2 must be layout-compatible with float[2]");
   static_assert (sizeof (FPOINT3) == 3 * sizeof (float), "FPOINT3 must be layout-compatible with float[3]");
   static_assert (sizeof (FPOINT4) == 4 * sizeof (float), "FPOINT4 must be layout-compatible with float[4]");
   static_assert (sizeof (FVECTOR2) == 2 * sizeof (float), "FVECTOR2 must be layout-compatible with float[2]");
   static_assert (sizeof (FVECTOR3) == 3 * sizeof (float), "FVECTOR3 must be layout-compatible with float[3]");
   static_assert (sizeof (FVECTOR4) == 4 * sizeof (float), "FVECTOR4 must be layout-compatible with float[4]");
   static_assert (sizeof (FDIAGONAL2) == 2 * sizeof (float), "FDIAGONAL2 must be layout-compatible with float[2]");
   static_assert (sizeof (FDIAGONAL3) == 3 * sizeof (float), "FDIAGONAL3 must be layout-compatible with float[3]");
   static_assert (sizeof (FDIAGONAL4) == 4 * sizeof (float), "FDIAGONAL4 must be layout-compatible with float[4]");
   static_assert (sizeof (FQUAT4) == 4 * sizeof (float), "FQUAT4 must be layout-compatible with float[4]");
   static_assert (sizeof (FMATRIX33) == 9 * sizeof (float), "FMATRIX33 must be layout-compatible with float[9]");
   static_assert (sizeof (FMATRIX44) == 16 * sizeof (float), "FMATRIX44 must be layout-compatible with float[16]");
   static_assert (sizeof (FCYLINDRICAL3) == 3 * sizeof (float), "FCYLINDRICAL3 must be layout-compatible with float[3]");
   static_assert (sizeof (FGEOGRAPHIC3) == 3 * sizeof (float), "FGEOGRAPHIC3 must be layout-compatible with float[3]");
   static_assert (sizeof (FSPHERE4) == 4 * sizeof (float), "FSPHERE4 must be layout-compatible with float[4]");
   static_assert (sizeof (FELLIPSOID6) == 6 * sizeof (float), "FELLIPSOID6 must be layout-compatible with float[6]");
   static_assert (sizeof (FBOX6) == 6 * sizeof (float), "FBOX6 must be layout-compatible with float[6]");
   static_assert (sizeof (FRAY6) == 6 * sizeof (float), "FRAY6 must be layout-compatible with float[6]");
   static_assert (sizeof (FPLANE4) == 4 * sizeof (float), "FPLANE4 must be layout-compatible with float[4]");

   static_assert (std::is_trivially_copyable<FLOAT2>::value && std::is_standard_layout<FLOAT2>::value, "FLOAT2 must be plain data");
   static_assert (std::is_trivially_copyable<FLOAT3>::value && std::is_standard_layout<FLOAT3>::value, "FLOAT3 must be plain data");
   static_assert (std::is_trivially_copyable<FLOAT4>::value && std::is_standard_layout<FLOAT4>::value, "FLOAT4 must be plain data");
   static_assert (std::is_trivially_copyable<FPOINT2>::value && std::is_standard_layout<FPOINT2>::value, "FPOINT2 must be plain data");
   static_assert (std::is_trivially_copyable<FPOINT3>::value && std::is_standard_layout<FPOINT3>::value, "FPOINT3 must be plain data");
   static_assert (std::is_trivially_copyable<FPOINT4>::value && std::is_standard_layout<FPOINT4>::value, "FPOINT4 must be plain data");
   static_assert (std::is_trivially_copyable<FVECTOR2>::value && std::is_standard_layout<FVECTOR2>::value, "FVECTOR2 must be plain data");
   static_assert (std::is_trivially_copyable<FVECTOR3>::value && std::is_standard_layout<FVECTOR3>::value, "FVECTOR3 must be plain data");
   static_assert (std::is_trivially_copyable<FVECTOR4>::value && std::is_standard_layout<FVECTOR4>::value, "FVECTOR4 must be plain data");
   static_assert (std::is_trivially_copyable<FDIAGONAL2>::value && std::is_standard_layout<FDIAGONAL2>::value, "FDIAGONAL2 must be plain data");
   static_assert (std::is_trivially_copyable<FDIAGONAL3>::value && std::is_standard_layout<FDIAGONAL3>::value, "FDIAGONAL3 must be plain data");
   static_assert (std::is_trivially_copyable<FDIAGONAL4>::value && std::is_standard_layout<FDIAGONAL4>::value, "FDIAGONAL4 must be plain data");
   static_assert (std::is_trivially_copyable<FQUAT4>::value && std::is_standard_layout<FQUAT4>::value, "FQUAT4 must be plain data");
   static_assert (std::is_trivially_copyable<FMATRIX33>::value && std::is_standard_layout<FMATRIX33>::value, "FMATRIX33 must be plain data");
   static_assert (std::is_trivially_copyable<FMATRIX44>::value && std::is_standard_layout<FMATRIX44>::value, "FMATRIX44 must be plain data");
   static_assert (std::is_trivially_copyable<FCYLINDRICAL3>::value && std::is_standard_layout<FCYLINDRICAL3>::value, "FCYLINDRICAL3 must be plain data");
   static_assert (std::is_trivially_copyable<FGEOGRAPHIC3>::value && std::is_standard_layout<FGEOGRAPHIC3>::value, "FGEOGRAPHIC3 must be plain data");
   static_assert (std::is_trivially_copyable<FSPHERE4>::value && std::is_standard_layout<FSPHERE4>::value, "FSPHERE4 must be plain data");
   static_assert (std::is_trivially_copyable<FELLIPSOID6>::value && std::is_standard_layout<FELLIPSOID6>::value, "FELLIPSOID6 must be plain data");
   static_assert (std::is_trivially_copyable<FBOX6>::value && std::is_standard_layout<FBOX6>::value, "FBOX6 must be plain data");
   static_assert (std::is_trivially_copyable<FRAY6>::value && std::is_standard_layout<FRAY6>::value, "FRAY6 must be plain data");
   static_assert (std::is_trivially_copyable<FPLANE4>::value && std::is_standard_layout<FPLANE4>::value, "FPLANE4 must be plain data");

   /****************************************************************************************************************************
   **                                                          Angles                                                         **
   ****************************************************************************************************************************/

   float Radians (float fDegrees)
   {
      return fDegrees * (static_cast<float> (PI) / 180.0f);
   }

   float Degrees (float fRadians)
   {
      return fRadians * (180.0f / static_cast<float> (PI));
   }

   float Angle_Wrap (float fAngle)
   {
      float fWrapped = std::remainder (fAngle, static_cast<float> (TWO_PI));

      if (fWrapped <= -static_cast<float> (PI))
         fWrapped += static_cast<float> (TWO_PI);

      return fWrapped;
   }

   /****************************************************************************************************************************
   **                                                         FPOINT2                                                         **
   ****************************************************************************************************************************/

   FVECTOR2 FPOINT2::operator- (const FPOINT2& fp2Other) const
   {
      FVECTOR2 fv2Result = { fX - fp2Other.fX, fY - fp2Other.fY };

      return fv2Result;
   }

   FPOINT2 FPOINT2::operator+ (const FVECTOR2& fv2Offset) const
   {
      FPOINT2 fp2Result = { fX + fv2Offset.fX, fY + fv2Offset.fY };

      return fp2Result;
   }

   FPOINT2 FPOINT2::operator- (const FVECTOR2& fv2Offset) const
   {
      FPOINT2 fp2Result = { fX - fv2Offset.fX, fY - fv2Offset.fY };

      return fp2Result;
   }

   FPOINT2& FPOINT2::operator+= (const FVECTOR2& fv2Offset)
   {
      fX += fv2Offset.fX;
      fY += fv2Offset.fY;

      return *this;
   }

   FPOINT2& FPOINT2::operator-= (const FVECTOR2& fv2Offset)
   {
      fX -= fv2Offset.fX;
      fY -= fv2Offset.fY;

      return *this;
   }

   float FPOINT2::Distance (const FPOINT2& fp2Other) const
   {
      return (*this - fp2Other).Length ();
   }

   float FPOINT2::Distance_Squared (const FPOINT2& fp2Other) const
   {
      return (*this - fp2Other).Length_Squared ();
   }

   FPOINT2 FPOINT2::Interpolate (const FPOINT2& fp2Target, float fT) const
   {
      FPOINT2 fp2Result = { fX + (fp2Target.fX - fX) * fT, fY + (fp2Target.fY - fY) * fT };

      return fp2Result;
   }

   FVECTOR2 FPOINT2::Vector () const
   {
      FVECTOR2 fv2Result = { fX, fY };

      return fv2Result;
   }

   FPOINT3 FPOINT2::Homogeneous () const
   {
      FPOINT3 fp3Result = { fX, fY, 1.0f };

      return fp3Result;
   }

   /****************************************************************************************************************************
   **                                                         FPOINT3                                                         **
   ****************************************************************************************************************************/

   FVECTOR3 FPOINT3::operator- (const FPOINT3& fp3Other) const
   {
      FVECTOR3 fv3Result = { fX - fp3Other.fX, fY - fp3Other.fY, fZ - fp3Other.fZ };

      return fv3Result;
   }

   FPOINT3 FPOINT3::operator+ (const FVECTOR3& fv3Offset) const
   {
      FPOINT3 fp3Result = { fX + fv3Offset.fX, fY + fv3Offset.fY, fZ + fv3Offset.fZ };

      return fp3Result;
   }

   FPOINT3 FPOINT3::operator- (const FVECTOR3& fv3Offset) const
   {
      FPOINT3 fp3Result = { fX - fv3Offset.fX, fY - fv3Offset.fY, fZ - fv3Offset.fZ };

      return fp3Result;
   }

   FPOINT3& FPOINT3::operator+= (const FVECTOR3& fv3Offset)
   {
      fX += fv3Offset.fX;
      fY += fv3Offset.fY;
      fZ += fv3Offset.fZ;

      return *this;
   }

   FPOINT3& FPOINT3::operator-= (const FVECTOR3& fv3Offset)
   {
      fX -= fv3Offset.fX;
      fY -= fv3Offset.fY;
      fZ -= fv3Offset.fZ;

      return *this;
   }

   float FPOINT3::Distance (const FPOINT3& fp3Other) const
   {
      return (*this - fp3Other).Length ();
   }

   float FPOINT3::Distance_Squared (const FPOINT3& fp3Other) const
   {
      return (*this - fp3Other).Length_Squared ();
   }

   FPOINT3 FPOINT3::Interpolate (const FPOINT3& fp3Target, float fT) const
   {
      FPOINT3 fp3Result = { fX + (fp3Target.fX - fX) * fT, fY + (fp3Target.fY - fY) * fT, fZ + (fp3Target.fZ - fZ) * fT };

      return fp3Result;
   }

   FVECTOR3 FPOINT3::Vector () const
   {
      FVECTOR3 fv3Result = { fX, fY, fZ };

      return fv3Result;
   }

   FPOINT4 FPOINT3::Homogeneous () const
   {
      FPOINT4 fp4Result = { fX, fY, fZ, 1.0f };

      return fp4Result;
   }

   // Only meaningful for a 2D point in homogeneous form. A zero z (a point at
   // infinity) is returned undivided.
   FPOINT2 FPOINT3::Cartesian () const
   {
      FPOINT2 fp2Result = { fX, fY };

      if (fZ != 0.0f)
      {
         fp2Result.fX /= fZ;
         fp2Result.fY /= fZ;
      }

      return fp2Result;
   }

   /****************************************************************************************************************************
   **                                                         FPOINT4                                                         **
   ****************************************************************************************************************************/

   FVECTOR4 FPOINT4::operator- (const FPOINT4& fp4Other) const
   {
      FVECTOR4 fv4Result = { fX - fp4Other.fX, fY - fp4Other.fY, fZ - fp4Other.fZ, fW - fp4Other.fW };

      return fv4Result;
   }

   FPOINT4 FPOINT4::operator+ (const FVECTOR4& fv4Offset) const
   {
      FPOINT4 fp4Result = { fX + fv4Offset.fX, fY + fv4Offset.fY, fZ + fv4Offset.fZ, fW + fv4Offset.fW };

      return fp4Result;
   }

   FPOINT4 FPOINT4::operator- (const FVECTOR4& fv4Offset) const
   {
      FPOINT4 fp4Result = { fX - fv4Offset.fX, fY - fv4Offset.fY, fZ - fv4Offset.fZ, fW - fv4Offset.fW };

      return fp4Result;
   }

   FPOINT4& FPOINT4::operator+= (const FVECTOR4& fv4Offset)
   {
      fX += fv4Offset.fX;
      fY += fv4Offset.fY;
      fZ += fv4Offset.fZ;
      fW += fv4Offset.fW;

      return *this;
   }

   FPOINT4& FPOINT4::operator-= (const FVECTOR4& fv4Offset)
   {
      fX -= fv4Offset.fX;
      fY -= fv4Offset.fY;
      fZ -= fv4Offset.fZ;
      fW -= fv4Offset.fW;

      return *this;
   }

   float FPOINT4::Distance (const FPOINT4& fp4Other) const
   {
      return (*this - fp4Other).Length ();
   }

   float FPOINT4::Distance_Squared (const FPOINT4& fp4Other) const
   {
      return (*this - fp4Other).Length_Squared ();
   }

   FPOINT4 FPOINT4::Interpolate (const FPOINT4& fp4Target, float fT) const
   {
      FPOINT4 fp4Result = { fX + (fp4Target.fX - fX) * fT, fY + (fp4Target.fY - fY) * fT, fZ + (fp4Target.fZ - fZ) * fT, fW + (fp4Target.fW - fW) * fT };

      return fp4Result;
   }

   // The offset from the origin (0, 0, 0, 1), so w drops to 0.
   FVECTOR4 FPOINT4::Vector () const
   {
      FVECTOR4 fv4Result = { fX, fY, fZ, fW - 1.0f };

      return fv4Result;
   }

   // A zero w (a point at infinity) is returned undivided.
   FPOINT3 FPOINT4::Cartesian () const
   {
      FPOINT3 fp3Result = { fX, fY, fZ };

      if (fW != 0.0f)
      {
         fp3Result.fX /= fW;
         fp3Result.fY /= fW;
         fp3Result.fZ /= fW;
      }

      return fp3Result;
   }

   /****************************************************************************************************************************
   **                                                         FVECTOR2                                                        **
   ****************************************************************************************************************************/

   FVECTOR2 FVECTOR2::operator+ (const FVECTOR2& fv2Other) const
   {
      FVECTOR2 fv2Result = { fX + fv2Other.fX, fY + fv2Other.fY };

      return fv2Result;
   }

   FVECTOR2 FVECTOR2::operator- (const FVECTOR2& fv2Other) const
   {
      FVECTOR2 fv2Result = { fX - fv2Other.fX, fY - fv2Other.fY };

      return fv2Result;
   }

   FVECTOR2 FVECTOR2::operator- () const
   {
      FVECTOR2 fv2Result = { -fX, -fY };

      return fv2Result;
   }

   FVECTOR2 FVECTOR2::operator* (float fScale) const
   {
      FVECTOR2 fv2Result = { fX * fScale, fY * fScale };

      return fv2Result;
   }

   FVECTOR2 FVECTOR2::operator/ (float fScale) const
   {
      FVECTOR2 fv2Result = { fX / fScale, fY / fScale };

      return fv2Result;
   }

   FVECTOR2& FVECTOR2::operator+= (const FVECTOR2& fv2Other)
   {
      fX += fv2Other.fX;
      fY += fv2Other.fY;

      return *this;
   }

   FVECTOR2& FVECTOR2::operator-= (const FVECTOR2& fv2Other)
   {
      fX -= fv2Other.fX;
      fY -= fv2Other.fY;

      return *this;
   }

   FVECTOR2& FVECTOR2::operator*= (float fScale)
   {
      fX *= fScale;
      fY *= fScale;

      return *this;
   }

   FVECTOR2& FVECTOR2::operator/= (float fScale)
   {
      fX /= fScale;
      fY /= fScale;

      return *this;
   }

   float FVECTOR2::Dot (const FVECTOR2& fv2Other) const
   {
      return fX * fv2Other.fX + fY * fv2Other.fY;
   }

   // The z of the 3D cross product: the signed area of the parallelogram.
   float FVECTOR2::Cross (const FVECTOR2& fv2Other) const
   {
      return fX * fv2Other.fY - fY * fv2Other.fX;
   }

   float FVECTOR2::Length () const
   {
      return std::sqrt (Length_Squared ());
   }

   float FVECTOR2::Length_Squared () const
   {
      return Dot (*this);
   }

   // A zero vector stays zero.
   FVECTOR2 FVECTOR2::Unit () const
   {
      FVECTOR2 fv2Result = *this;
      float    fLength   = Length ();

      if (fLength > 0.0f)
         fv2Result /= fLength;

      return fv2Result;
   }

   // Unsigned, 0 to static_cast<float> (PI).
   float FVECTOR2::Angle (const FVECTOR2& fv2Other) const
   {
      return std::atan2 (std::fabs (Cross (fv2Other)), Dot (fv2Other));
   }

   // A quarter turn counterclockwise.
   FVECTOR2 FVECTOR2::Perpendicular () const
   {
      FVECTOR2 fv2Result = { -fY, fX };

      return fv2Result;
   }

   // The part along fv2Onto; zero when fv2Onto is zero.
   FVECTOR2 FVECTOR2::Project (const FVECTOR2& fv2Onto) const
   {
      FVECTOR2 fv2Result       = { 0.0f, 0.0f };
      float    fLength_Squared = fv2Onto.Length_Squared ();

      if (fLength_Squared > 0.0f)
         fv2Result = fv2Onto * (Dot (fv2Onto) / fLength_Squared);

      return fv2Result;
   }

   // The part across fv2From.
   FVECTOR2 FVECTOR2::Reject (const FVECTOR2& fv2From) const
   {
      return *this - Project (fv2From);
   }

   // Mirrored across the line whose normal is fv2Normal.
   FVECTOR2 FVECTOR2::Reflect (const FVECTOR2& fv2Normal) const
   {
      return *this - Project (fv2Normal) * 2.0f;
   }

   FVECTOR2 FVECTOR2::Interpolate (const FVECTOR2& fv2Target, float fT) const
   {
      return *this + (fv2Target - *this) * fT;
   }

   FPOINT2 FVECTOR2::Point () const
   {
      FPOINT2 fp2Result = { fX, fY };

      return fp2Result;
   }

   FVECTOR3 FVECTOR2::Homogeneous () const
   {
      FVECTOR3 fv3Result = { fX, fY, 0.0f };

      return fv3Result;
   }

   /****************************************************************************************************************************
   **                                                         FVECTOR3                                                        **
   ****************************************************************************************************************************/

   FVECTOR3 FVECTOR3::operator+ (const FVECTOR3& fv3Other) const
   {
      FVECTOR3 fv3Result = { fX + fv3Other.fX, fY + fv3Other.fY, fZ + fv3Other.fZ };

      return fv3Result;
   }

   FVECTOR3 FVECTOR3::operator- (const FVECTOR3& fv3Other) const
   {
      FVECTOR3 fv3Result = { fX - fv3Other.fX, fY - fv3Other.fY, fZ - fv3Other.fZ };

      return fv3Result;
   }

   FVECTOR3 FVECTOR3::operator- () const
   {
      FVECTOR3 fv3Result = { -fX, -fY, -fZ };

      return fv3Result;
   }

   FVECTOR3 FVECTOR3::operator* (float fScale) const
   {
      FVECTOR3 fv3Result = { fX * fScale, fY * fScale, fZ * fScale };

      return fv3Result;
   }

   FVECTOR3 FVECTOR3::operator/ (float fScale) const
   {
      FVECTOR3 fv3Result = { fX / fScale, fY / fScale, fZ / fScale };

      return fv3Result;
   }

   FVECTOR3& FVECTOR3::operator+= (const FVECTOR3& fv3Other)
   {
      fX += fv3Other.fX;
      fY += fv3Other.fY;
      fZ += fv3Other.fZ;

      return *this;
   }

   FVECTOR3& FVECTOR3::operator-= (const FVECTOR3& fv3Other)
   {
      fX -= fv3Other.fX;
      fY -= fv3Other.fY;
      fZ -= fv3Other.fZ;

      return *this;
   }

   FVECTOR3& FVECTOR3::operator*= (float fScale)
   {
      fX *= fScale;
      fY *= fScale;
      fZ *= fScale;

      return *this;
   }

   FVECTOR3& FVECTOR3::operator/= (float fScale)
   {
      fX /= fScale;
      fY /= fScale;
      fZ /= fScale;

      return *this;
   }

   float FVECTOR3::Dot (const FVECTOR3& fv3Other) const
   {
      return fX * fv3Other.fX + fY * fv3Other.fY + fZ * fv3Other.fZ;
   }

   FVECTOR3 FVECTOR3::Cross (const FVECTOR3& fv3Other) const
   {
      FVECTOR3 fv3Result = { fY * fv3Other.fZ - fZ * fv3Other.fY, fZ * fv3Other.fX - fX * fv3Other.fZ, fX * fv3Other.fY - fY * fv3Other.fX };

      return fv3Result;
   }

   float FVECTOR3::Length () const
   {
      return std::sqrt (Length_Squared ());
   }

   float FVECTOR3::Length_Squared () const
   {
      return Dot (*this);
   }

   // A zero vector stays zero.
   FVECTOR3 FVECTOR3::Unit () const
   {
      FVECTOR3 fv3Result = *this;
      float    fLength   = Length ();

      if (fLength > 0.0f)
         fv3Result /= fLength;

      return fv3Result;
   }

   // Unsigned, 0 to static_cast<float> (PI).
   float FVECTOR3::Angle (const FVECTOR3& fv3Other) const
   {
      return std::atan2 (Cross (fv3Other).Length (), Dot (fv3Other));
   }

   // A unit vector at right angles to this one, crossed with the axis it lies
   // least along; zero when this is zero.
   FVECTOR3 FVECTOR3::Perpendicular () const
   {
      FVECTOR3 fv3Axis = { 0.0f, 0.0f, 1.0f };
      float    fX_Abs  = std::fabs (fX);
      float    fY_Abs  = std::fabs (fY);
      float    fZ_Abs  = std::fabs (fZ);

      if (fX_Abs <= fY_Abs  &&  fX_Abs <= fZ_Abs)
         fv3Axis = { 1.0f, 0.0f, 0.0f };
      else if (fY_Abs <= fZ_Abs)
         fv3Axis = { 0.0f, 1.0f, 0.0f };

      return Cross (fv3Axis).Unit ();
   }

   // The part along fv3Onto; zero when fv3Onto is zero.
   FVECTOR3 FVECTOR3::Project (const FVECTOR3& fv3Onto) const
   {
      FVECTOR3 fv3Result       = { 0.0f, 0.0f, 0.0f };
      float    fLength_Squared = fv3Onto.Length_Squared ();

      if (fLength_Squared > 0.0f)
         fv3Result = fv3Onto * (Dot (fv3Onto) / fLength_Squared);

      return fv3Result;
   }

   // The part across fv3From.
   FVECTOR3 FVECTOR3::Reject (const FVECTOR3& fv3From) const
   {
      return *this - Project (fv3From);
   }

   // Mirrored across the plane whose normal is fv3Normal.
   FVECTOR3 FVECTOR3::Reflect (const FVECTOR3& fv3Normal) const
   {
      return *this - Project (fv3Normal) * 2.0f;
   }

   FVECTOR3 FVECTOR3::Interpolate (const FVECTOR3& fv3Target, float fT) const
   {
      return *this + (fv3Target - *this) * fT;
   }

   FPOINT3 FVECTOR3::Point () const
   {
      FPOINT3 fp3Result = { fX, fY, fZ };

      return fp3Result;
   }

   FVECTOR4 FVECTOR3::Homogeneous () const
   {
      FVECTOR4 fv4Result = { fX, fY, fZ, 0.0f };

      return fv4Result;
   }

   // Only meaningful for a 2D vector in homogeneous form (z = 0).
   FVECTOR2 FVECTOR3::Cartesian () const
   {
      FVECTOR2 fv2Result = { fX, fY };

      return fv2Result;
   }

   /****************************************************************************************************************************
   **                                                         FVECTOR4                                                        **
   ****************************************************************************************************************************/

   FVECTOR4 FVECTOR4::operator+ (const FVECTOR4& fv4Other) const
   {
      FVECTOR4 fv4Result = { fX + fv4Other.fX, fY + fv4Other.fY, fZ + fv4Other.fZ, fW + fv4Other.fW };

      return fv4Result;
   }

   FVECTOR4 FVECTOR4::operator- (const FVECTOR4& fv4Other) const
   {
      FVECTOR4 fv4Result = { fX - fv4Other.fX, fY - fv4Other.fY, fZ - fv4Other.fZ, fW - fv4Other.fW };

      return fv4Result;
   }

   FVECTOR4 FVECTOR4::operator- () const
   {
      FVECTOR4 fv4Result = { -fX, -fY, -fZ, -fW };

      return fv4Result;
   }

   FVECTOR4 FVECTOR4::operator* (float fScale) const
   {
      FVECTOR4 fv4Result = { fX * fScale, fY * fScale, fZ * fScale, fW * fScale };

      return fv4Result;
   }

   FVECTOR4 FVECTOR4::operator/ (float fScale) const
   {
      FVECTOR4 fv4Result = { fX / fScale, fY / fScale, fZ / fScale, fW / fScale };

      return fv4Result;
   }

   FVECTOR4& FVECTOR4::operator+= (const FVECTOR4& fv4Other)
   {
      fX += fv4Other.fX;
      fY += fv4Other.fY;
      fZ += fv4Other.fZ;
      fW += fv4Other.fW;

      return *this;
   }

   FVECTOR4& FVECTOR4::operator-= (const FVECTOR4& fv4Other)
   {
      fX -= fv4Other.fX;
      fY -= fv4Other.fY;
      fZ -= fv4Other.fZ;
      fW -= fv4Other.fW;

      return *this;
   }

   FVECTOR4& FVECTOR4::operator*= (float fScale)
   {
      fX *= fScale;
      fY *= fScale;
      fZ *= fScale;
      fW *= fScale;

      return *this;
   }

   FVECTOR4& FVECTOR4::operator/= (float fScale)
   {
      fX /= fScale;
      fY /= fScale;
      fZ /= fScale;
      fW /= fScale;

      return *this;
   }

   float FVECTOR4::Dot (const FVECTOR4& fv4Other) const
   {
      return fX * fv4Other.fX + fY * fv4Other.fY + fZ * fv4Other.fZ + fW * fv4Other.fW;
   }

   float FVECTOR4::Length () const
   {
      return std::sqrt (Length_Squared ());
   }

   float FVECTOR4::Length_Squared () const
   {
      return Dot (*this);
   }

   // A zero vector stays zero.
   FVECTOR4 FVECTOR4::Unit () const
   {
      FVECTOR4 fv4Result = *this;
      float    fLength   = Length ();

      if (fLength > 0.0f)
         fv4Result /= fLength;

      return fv4Result;
   }

   FVECTOR4 FVECTOR4::Interpolate (const FVECTOR4& fv4Target, float fT) const
   {
      return *this + (fv4Target - *this) * fT;
   }

   // The origin (0, 0, 0, 1) moved by this vector, so w rises to 1.
   FPOINT4 FVECTOR4::Point () const
   {
      FPOINT4 fp4Result = { fX, fY, fZ, fW + 1.0f };

      return fp4Result;
   }

   FVECTOR3 FVECTOR4::Cartesian () const
   {
      FVECTOR3 fv3Result = { fX, fY, fZ };

      return fv3Result;
   }

   /****************************************************************************************************************************
   **                                                        FDIAGONAL2                                                       **
   ****************************************************************************************************************************/

   FDIAGONAL2 FDIAGONAL2::operator* (const FDIAGONAL2& fd2Other) const
   {
      FDIAGONAL2 fd2Result = { fX * fd2Other.fX, fY * fd2Other.fY };

      return fd2Result;
   }

   FVECTOR2 FDIAGONAL2::operator* (const FVECTOR2& fv2Direction) const
   {
      FVECTOR2 fv2Result = { fX * fv2Direction.fX, fY * fv2Direction.fY };

      return fv2Result;
   }

   FPOINT2 FDIAGONAL2::operator* (const FPOINT2& fp2Location) const
   {
      FPOINT2 fp2Result = { fX * fp2Location.fX, fY * fp2Location.fY };

      return fp2Result;
   }

   FDIAGONAL2& FDIAGONAL2::operator*= (const FDIAGONAL2& fd2Other)
   {
      fX *= fd2Other.fX;
      fY *= fd2Other.fY;

      return *this;
   }

   // A zero axis stays zero (the pseudo-inverse), so a flattened axis never
   // becomes infinite.
   FDIAGONAL2 FDIAGONAL2::Inverse () const
   {
      FDIAGONAL2 fd2Result = { 0.0f, 0.0f };

      if (fX != 0.0f)
         fd2Result.fX = 1.0f / fX;
      if (fY != 0.0f)
         fd2Result.fY = 1.0f / fY;

      return fd2Result;
   }

   float FDIAGONAL2::Determinant () const
   {
      return fX * fY;
   }

   float FDIAGONAL2::Maximum () const
   {
      return std::fmax (fX, fY);
   }

   float FDIAGONAL2::Minimum () const
   {
      return std::fmin (fX, fY);
   }

   FDIAGONAL3 FDIAGONAL2::Homogeneous () const
   {
      FDIAGONAL3 fd3Result = { fX, fY, 1.0f };

      return fd3Result;
   }

   FDIAGONAL2 FDIAGONAL2::Identity ()
   {
      FDIAGONAL2 fd2Result = { 1.0f, 1.0f };

      return fd2Result;
   }

   /****************************************************************************************************************************
   **                                                        FDIAGONAL3                                                       **
   ****************************************************************************************************************************/

   FDIAGONAL3 FDIAGONAL3::operator* (const FDIAGONAL3& fd3Other) const
   {
      FDIAGONAL3 fd3Result = { fX * fd3Other.fX, fY * fd3Other.fY, fZ * fd3Other.fZ };

      return fd3Result;
   }

   FVECTOR3 FDIAGONAL3::operator* (const FVECTOR3& fv3Direction) const
   {
      FVECTOR3 fv3Result = { fX * fv3Direction.fX, fY * fv3Direction.fY, fZ * fv3Direction.fZ };

      return fv3Result;
   }

   FPOINT3 FDIAGONAL3::operator* (const FPOINT3& fp3Location) const
   {
      FPOINT3 fp3Result = { fX * fp3Location.fX, fY * fp3Location.fY, fZ * fp3Location.fZ };

      return fp3Result;
   }

   FDIAGONAL3& FDIAGONAL3::operator*= (const FDIAGONAL3& fd3Other)
   {
      fX *= fd3Other.fX;
      fY *= fd3Other.fY;
      fZ *= fd3Other.fZ;

      return *this;
   }

   // A zero axis stays zero (the pseudo-inverse), so a flattened axis never
   // becomes infinite.
   FDIAGONAL3 FDIAGONAL3::Inverse () const
   {
      FDIAGONAL3 fd3Result = { 0.0f, 0.0f, 0.0f };

      if (fX != 0.0f)
         fd3Result.fX = 1.0f / fX;
      if (fY != 0.0f)
         fd3Result.fY = 1.0f / fY;
      if (fZ != 0.0f)
         fd3Result.fZ = 1.0f / fZ;

      return fd3Result;
   }

   float FDIAGONAL3::Determinant () const
   {
      return fX * fY * fZ;
   }

   float FDIAGONAL3::Maximum () const
   {
      return std::fmax (std::fmax (fX, fY), fZ);
   }

   float FDIAGONAL3::Minimum () const
   {
      return std::fmin (std::fmin (fX, fY), fZ);
   }

   FDIAGONAL4 FDIAGONAL3::Homogeneous () const
   {
      FDIAGONAL4 fd4Result = { fX, fY, fZ, 1.0f };

      return fd4Result;
   }

   // Only meaningful for a 2D diagonal in homogeneous form (z = 1).
   FDIAGONAL2 FDIAGONAL3::Cartesian () const
   {
      FDIAGONAL2 fd2Result = { fX, fY };

      return fd2Result;
   }

   FDIAGONAL3 FDIAGONAL3::Identity ()
   {
      FDIAGONAL3 fd3Result = { 1.0f, 1.0f, 1.0f };

      return fd3Result;
   }

   /****************************************************************************************************************************
   **                                                        FDIAGONAL4                                                       **
   ****************************************************************************************************************************/

   FDIAGONAL4 FDIAGONAL4::operator* (const FDIAGONAL4& fd4Other) const
   {
      FDIAGONAL4 fd4Result = { fX * fd4Other.fX, fY * fd4Other.fY, fZ * fd4Other.fZ, fW * fd4Other.fW };

      return fd4Result;
   }

   FVECTOR4 FDIAGONAL4::operator* (const FVECTOR4& fv4Direction) const
   {
      FVECTOR4 fv4Result = { fX * fv4Direction.fX, fY * fv4Direction.fY, fZ * fv4Direction.fZ, fW * fv4Direction.fW };

      return fv4Result;
   }

   FPOINT4 FDIAGONAL4::operator* (const FPOINT4& fp4Location) const
   {
      FPOINT4 fp4Result = { fX * fp4Location.fX, fY * fp4Location.fY, fZ * fp4Location.fZ, fW * fp4Location.fW };

      return fp4Result;
   }

   FDIAGONAL4& FDIAGONAL4::operator*= (const FDIAGONAL4& fd4Other)
   {
      fX *= fd4Other.fX;
      fY *= fd4Other.fY;
      fZ *= fd4Other.fZ;
      fW *= fd4Other.fW;

      return *this;
   }

   // A zero axis stays zero (the pseudo-inverse), so a flattened axis never
   // becomes infinite.
   FDIAGONAL4 FDIAGONAL4::Inverse () const
   {
      FDIAGONAL4 fd4Result = { 0.0f, 0.0f, 0.0f, 0.0f };

      if (fX != 0.0f)
         fd4Result.fX = 1.0f / fX;
      if (fY != 0.0f)
         fd4Result.fY = 1.0f / fY;
      if (fZ != 0.0f)
         fd4Result.fZ = 1.0f / fZ;
      if (fW != 0.0f)
         fd4Result.fW = 1.0f / fW;

      return fd4Result;
   }

   float FDIAGONAL4::Determinant () const
   {
      return fX * fY * fZ * fW;
   }

   float FDIAGONAL4::Maximum () const
   {
      return std::fmax (std::fmax (fX, fY), std::fmax (fZ, fW));
   }

   float FDIAGONAL4::Minimum () const
   {
      return std::fmin (std::fmin (fX, fY), std::fmin (fZ, fW));
   }

   FDIAGONAL3 FDIAGONAL4::Cartesian () const
   {
      FDIAGONAL3 fd3Result = { fX, fY, fZ };

      return fd3Result;
   }

   FDIAGONAL4 FDIAGONAL4::Identity ()
   {
      FDIAGONAL4 fd4Result = { 1.0f, 1.0f, 1.0f, 1.0f };

      return fd4Result;
   }

   /****************************************************************************************************************************
   **                                                          FQUAT4                                                         **
   ****************************************************************************************************************************/

   FQUAT4 FQUAT4::operator* (const FQUAT4& fq4Other) const
   {
      FQUAT4 fq4Result =
      {
         fW * fq4Other.fX + fX * fq4Other.fW + fY * fq4Other.fZ - fZ * fq4Other.fY,
         fW * fq4Other.fY - fX * fq4Other.fZ + fY * fq4Other.fW + fZ * fq4Other.fX,
         fW * fq4Other.fZ + fX * fq4Other.fY - fY * fq4Other.fX + fZ * fq4Other.fW,
         fW * fq4Other.fW - fX * fq4Other.fX - fY * fq4Other.fY - fZ * fq4Other.fZ,
      };

      return fq4Result;
   }

   FQUAT4& FQUAT4::operator*= (const FQUAT4& fq4Other)
   {
      *this = *this * fq4Other;

      return *this;
   }

   float FQUAT4::Dot (const FQUAT4& fq4Other) const
   {
      return fX * fq4Other.fX + fY * fq4Other.fY + fZ * fq4Other.fZ + fW * fq4Other.fW;
   }

   float FQUAT4::Length () const
   {
      return std::sqrt (Length_Squared ());
   }

   float FQUAT4::Length_Squared () const
   {
      return Dot (*this);
   }

   // A zero quaternion becomes the identity, the only rotation it can stand for.
   FQUAT4 FQUAT4::Unit () const
   {
      FQUAT4 fq4Result = Identity ();
      float  fLength   = Length ();

      if (fLength > 0.0f)
         fq4Result = { fX / fLength, fY / fLength, fZ / fLength, fW / fLength };

      return fq4Result;
   }

   FQUAT4 FQUAT4::Conjugate () const
   {
      FQUAT4 fq4Result = { -fX, -fY, -fZ, fW };

      return fq4Result;
   }

   // For a unit quaternion this is the conjugate. A zero quaternion becomes the
   // identity.
   FQUAT4 FQUAT4::Inverse () const
   {
      FQUAT4 fq4Result       = Identity ();
      float  fLength_Squared = Length_Squared ();

      if (fLength_Squared > 0.0f)
         fq4Result = { -fX / fLength_Squared, -fY / fLength_Squared, -fZ / fLength_Squared, fW / fLength_Squared };

      return fq4Result;
   }

   // The identity has no axis, so it gives zero.
   FVECTOR3 FQUAT4::Axis () const
   {
      FVECTOR3 fv3Imaginary = { fX, fY, fZ };

      return fv3Imaginary.Unit ();
   }

   // 0 to 2 static_cast<float> (PI), about Axis ().
   float FQUAT4::Angle () const
   {
      FVECTOR3 fv3Imaginary = { fX, fY, fZ };

      return 2.0f * std::atan2 (fv3Imaginary.Length (), fW);
   }

   FVECTOR3 FQUAT4::Rotate (const FVECTOR3& fv3Direction) const
   {
      FVECTOR3 fv3Imaginary = { fX, fY, fZ };
      FVECTOR3 fv3Twist     = fv3Imaginary.Cross (fv3Direction) * 2.0f;

      return fv3Direction + fv3Twist * fW + fv3Imaginary.Cross (fv3Twist);
   }

   // A point rotates about the origin.
   FPOINT3 FQUAT4::Rotate (const FPOINT3& fp3Location) const
   {
      return Rotate (fp3Location.Vector ()).Point ();
   }

   // Spherical interpolation along the shorter arc (q and -q are the same
   // rotation). Nearly equal rotations interpolate linearly, where the sine
   // in the spherical form would lose precision.
   FQUAT4 FQUAT4::Interpolate (const FQUAT4& fq4Target, float fT) const
   {
      FQUAT4 fq4Result;
      FQUAT4 fq4End    = fq4Target;
      float  fDot      = Dot (fq4Target);

      if (fDot < 0.0f)
      {
         fq4End = { -fq4Target.fX, -fq4Target.fY, -fq4Target.fZ, -fq4Target.fW };
         fDot = -fDot;
      }

      if (fDot > 0.9995f)
      {
         fq4Result = { fX + (fq4End.fX - fX) * fT, fY + (fq4End.fY - fY) * fT, fZ + (fq4End.fZ - fZ) * fT, fW + (fq4End.fW - fW) * fT };
         fq4Result = fq4Result.Unit ();
      }
      else
      {
         float fTheta = std::acos (fDot);
         float fSin   = std::sin (fTheta);
         float fStart = std::sin ((1.0f - fT) * fTheta) / fSin;
         float fEnd   = std::sin (fT * fTheta) / fSin;

         fq4Result = { fX * fStart + fq4End.fX * fEnd, fY * fStart + fq4End.fY * fEnd, fZ * fStart + fq4End.fZ * fEnd, fW * fStart + fq4End.fW * fEnd };
      }

      return fq4Result;
   }

   FMATRIX33 FQUAT4::Matrix () const
   {
      return FMATRIX33::Rotation (*this);
   }

   FQUAT4 FQUAT4::Identity ()
   {
      FQUAT4 fq4Result = { 0.0f, 0.0f, 0.0f, 1.0f };

      return fq4Result;
   }

   // The axis need not be unit length.
   FQUAT4 FQUAT4::Axis_Angle (const FVECTOR3& fv3Axis, float fAngle)
   {
      FVECTOR3 fv3Axis_Unit = fv3Axis.Unit ();
      float    fSin         = std::sin (fAngle * 0.5f);
      FQUAT4   fq4Result    = { fv3Axis_Unit.fX * fSin, fv3Axis_Unit.fY * fSin, fv3Axis_Unit.fZ * fSin, std::cos (fAngle * 0.5f) };

      return fq4Result;
   }

   // The shortest rotation turning one direction onto another. Opposite
   // directions have no unique shortest arc, so they take a half turn about an
   // axis perpendicular to the start.
   FQUAT4 FQUAT4::Arc (const FVECTOR3& fv3From, const FVECTOR3& fv3To)
   {
      FQUAT4   fq4Result;
      FVECTOR3 fv3From_Unit = fv3From.Unit ();
      FVECTOR3 fv3To_Unit   = fv3To.Unit ();
      float    fDot         = fv3From_Unit.Dot (fv3To_Unit);

      if (fDot < -0.999999f)
      {
         FVECTOR3 fv3Axis = fv3From_Unit.Perpendicular ();

         fq4Result = { fv3Axis.fX, fv3Axis.fY, fv3Axis.fZ, 0.0f };
      }
      else
      {
         FVECTOR3 fv3Cross = fv3From_Unit.Cross (fv3To_Unit);
         float    fW_Twice = std::sqrt ((1.0f + fDot) * 2.0f);

         fq4Result = { fv3Cross.fX / fW_Twice, fv3Cross.fY / fW_Twice, fv3Cross.fZ / fW_Twice, fW_Twice * 0.5f };
      }

      return fq4Result;
   }

   // A zero fv3AxisX gives the identity. A fv3AxisZ along fv3AxisX (or zero)
   // leaves the roll about fv3AxisX unchosen, so any perpendicular serves.
   FQUAT4 FQUAT4::Basis (const FVECTOR3& fv3AxisX, const FVECTOR3& fv3AxisZ)
   {
      FQUAT4   fq4Result = Identity ();
      FVECTOR3 fv3X      = fv3AxisX.Unit ();

      if (fv3X.Length_Squared () > 0.0f)
      {
         FVECTOR3   fv3Y     = fv3AxisZ.Cross (fv3X).Unit ();
         FDIAGONAL3 fd3Scale;

         if (fv3Y.Length_Squared () == 0.0f)
            fv3Y = fv3X.Perpendicular ();

         FMATRIX33::Basis (fv3X, fv3Y, fv3X.Cross (fv3Y)).Decompose (fq4Result, fd3Scale);
      }

      return fq4Result;
   }
}
