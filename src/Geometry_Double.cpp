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
   static_assert (sizeof (DOUBLE2) == 2 * sizeof (double), "DOUBLE2 must be layout-compatible with double[2]");
   static_assert (sizeof (DOUBLE3) == 3 * sizeof (double), "DOUBLE3 must be layout-compatible with double[3]");
   static_assert (sizeof (DOUBLE4) == 4 * sizeof (double), "DOUBLE4 must be layout-compatible with double[4]");
   static_assert (sizeof (DPOINT2) == 2 * sizeof (double), "DPOINT2 must be layout-compatible with double[2]");
   static_assert (sizeof (DPOINT3) == 3 * sizeof (double), "DPOINT3 must be layout-compatible with double[3]");
   static_assert (sizeof (DPOINT4) == 4 * sizeof (double), "DPOINT4 must be layout-compatible with double[4]");
   static_assert (sizeof (DVECTOR2) == 2 * sizeof (double), "DVECTOR2 must be layout-compatible with double[2]");
   static_assert (sizeof (DVECTOR3) == 3 * sizeof (double), "DVECTOR3 must be layout-compatible with double[3]");
   static_assert (sizeof (DVECTOR4) == 4 * sizeof (double), "DVECTOR4 must be layout-compatible with double[4]");
   static_assert (sizeof (DDIAGONAL2) == 2 * sizeof (double), "DDIAGONAL2 must be layout-compatible with double[2]");
   static_assert (sizeof (DDIAGONAL3) == 3 * sizeof (double), "DDIAGONAL3 must be layout-compatible with double[3]");
   static_assert (sizeof (DDIAGONAL4) == 4 * sizeof (double), "DDIAGONAL4 must be layout-compatible with double[4]");
   static_assert (sizeof (DQUAT4) == 4 * sizeof (double), "DQUAT4 must be layout-compatible with double[4]");
   static_assert (sizeof (DMATRIX33) == 9 * sizeof (double), "DMATRIX33 must be layout-compatible with double[9]");
   static_assert (sizeof (DMATRIX44) == 16 * sizeof (double), "DMATRIX44 must be layout-compatible with double[16]");
   static_assert (sizeof (DCYLINDRICAL3) == 3 * sizeof (double), "DCYLINDRICAL3 must be layout-compatible with double[3]");
   static_assert (sizeof (DGEOGRAPHIC3) == 3 * sizeof (double), "DGEOGRAPHIC3 must be layout-compatible with double[3]");
   static_assert (sizeof (DSPHERE4) == 4 * sizeof (double), "DSPHERE4 must be layout-compatible with double[4]");
   static_assert (sizeof (DELLIPSOID6) == 6 * sizeof (double), "DELLIPSOID6 must be layout-compatible with double[6]");
   static_assert (sizeof (DBOX6) == 6 * sizeof (double), "DBOX6 must be layout-compatible with double[6]");
   static_assert (sizeof (DRAY6) == 6 * sizeof (double), "DRAY6 must be layout-compatible with double[6]");
   static_assert (sizeof (DPLANE4) == 4 * sizeof (double), "DPLANE4 must be layout-compatible with double[4]");

   static_assert (std::is_trivially_copyable<DOUBLE2>::value && std::is_standard_layout<DOUBLE2>::value, "DOUBLE2 must be plain data");
   static_assert (std::is_trivially_copyable<DOUBLE3>::value && std::is_standard_layout<DOUBLE3>::value, "DOUBLE3 must be plain data");
   static_assert (std::is_trivially_copyable<DOUBLE4>::value && std::is_standard_layout<DOUBLE4>::value, "DOUBLE4 must be plain data");
   static_assert (std::is_trivially_copyable<DPOINT2>::value && std::is_standard_layout<DPOINT2>::value, "DPOINT2 must be plain data");
   static_assert (std::is_trivially_copyable<DPOINT3>::value && std::is_standard_layout<DPOINT3>::value, "DPOINT3 must be plain data");
   static_assert (std::is_trivially_copyable<DPOINT4>::value && std::is_standard_layout<DPOINT4>::value, "DPOINT4 must be plain data");
   static_assert (std::is_trivially_copyable<DVECTOR2>::value && std::is_standard_layout<DVECTOR2>::value, "DVECTOR2 must be plain data");
   static_assert (std::is_trivially_copyable<DVECTOR3>::value && std::is_standard_layout<DVECTOR3>::value, "DVECTOR3 must be plain data");
   static_assert (std::is_trivially_copyable<DVECTOR4>::value && std::is_standard_layout<DVECTOR4>::value, "DVECTOR4 must be plain data");
   static_assert (std::is_trivially_copyable<DDIAGONAL2>::value && std::is_standard_layout<DDIAGONAL2>::value, "DDIAGONAL2 must be plain data");
   static_assert (std::is_trivially_copyable<DDIAGONAL3>::value && std::is_standard_layout<DDIAGONAL3>::value, "DDIAGONAL3 must be plain data");
   static_assert (std::is_trivially_copyable<DDIAGONAL4>::value && std::is_standard_layout<DDIAGONAL4>::value, "DDIAGONAL4 must be plain data");
   static_assert (std::is_trivially_copyable<DQUAT4>::value && std::is_standard_layout<DQUAT4>::value, "DQUAT4 must be plain data");
   static_assert (std::is_trivially_copyable<DMATRIX33>::value && std::is_standard_layout<DMATRIX33>::value, "DMATRIX33 must be plain data");
   static_assert (std::is_trivially_copyable<DMATRIX44>::value && std::is_standard_layout<DMATRIX44>::value, "DMATRIX44 must be plain data");
   static_assert (std::is_trivially_copyable<DCYLINDRICAL3>::value && std::is_standard_layout<DCYLINDRICAL3>::value, "DCYLINDRICAL3 must be plain data");
   static_assert (std::is_trivially_copyable<DGEOGRAPHIC3>::value && std::is_standard_layout<DGEOGRAPHIC3>::value, "DGEOGRAPHIC3 must be plain data");
   static_assert (std::is_trivially_copyable<DSPHERE4>::value && std::is_standard_layout<DSPHERE4>::value, "DSPHERE4 must be plain data");
   static_assert (std::is_trivially_copyable<DELLIPSOID6>::value && std::is_standard_layout<DELLIPSOID6>::value, "DELLIPSOID6 must be plain data");
   static_assert (std::is_trivially_copyable<DBOX6>::value && std::is_standard_layout<DBOX6>::value, "DBOX6 must be plain data");
   static_assert (std::is_trivially_copyable<DRAY6>::value && std::is_standard_layout<DRAY6>::value, "DRAY6 must be plain data");
   static_assert (std::is_trivially_copyable<DPLANE4>::value && std::is_standard_layout<DPLANE4>::value, "DPLANE4 must be plain data");

   /****************************************************************************************************************************
   **                                                          Angles                                                         **
   ****************************************************************************************************************************/

   double Radians (double dDegrees)
   {
      return dDegrees * (PI / 180.0);
   }

   double Degrees (double dRadians)
   {
      return dRadians * (180.0 / PI);
   }

   double Angle_Wrap (double dAngle)
   {
      double dWrapped = std::remainder (dAngle, TWO_PI);

      if (dWrapped <= -PI)
         dWrapped += TWO_PI;

      return dWrapped;
   }

   /****************************************************************************************************************************
   **                                                         DPOINT2                                                         **
   ****************************************************************************************************************************/

   DVECTOR2 DPOINT2::operator- (const DPOINT2& dp2Other) const
   {
      DVECTOR2 dv2Result = { dX - dp2Other.dX, dY - dp2Other.dY };

      return dv2Result;
   }

   DPOINT2 DPOINT2::operator+ (const DVECTOR2& dv2Offset) const
   {
      DPOINT2 dp2Result = { dX + dv2Offset.dX, dY + dv2Offset.dY };

      return dp2Result;
   }

   DPOINT2 DPOINT2::operator- (const DVECTOR2& dv2Offset) const
   {
      DPOINT2 dp2Result = { dX - dv2Offset.dX, dY - dv2Offset.dY };

      return dp2Result;
   }

   DPOINT2& DPOINT2::operator+= (const DVECTOR2& dv2Offset)
   {
      dX += dv2Offset.dX;
      dY += dv2Offset.dY;

      return *this;
   }

   DPOINT2& DPOINT2::operator-= (const DVECTOR2& dv2Offset)
   {
      dX -= dv2Offset.dX;
      dY -= dv2Offset.dY;

      return *this;
   }

   double DPOINT2::Distance (const DPOINT2& dp2Other) const
   {
      return (*this - dp2Other).Length ();
   }

   double DPOINT2::Distance_Squared (const DPOINT2& dp2Other) const
   {
      return (*this - dp2Other).Length_Squared ();
   }

   DPOINT2 DPOINT2::Interpolate (const DPOINT2& dp2Target, double dT) const
   {
      DPOINT2 dp2Result = { dX + (dp2Target.dX - dX) * dT, dY + (dp2Target.dY - dY) * dT };

      return dp2Result;
   }

   DVECTOR2 DPOINT2::Vector () const
   {
      DVECTOR2 dv2Result = { dX, dY };

      return dv2Result;
   }

   DPOINT3 DPOINT2::Homogeneous () const
   {
      DPOINT3 dp3Result = { dX, dY, 1.0 };

      return dp3Result;
   }

   /****************************************************************************************************************************
   **                                                         DPOINT3                                                         **
   ****************************************************************************************************************************/

   DVECTOR3 DPOINT3::operator- (const DPOINT3& dp3Other) const
   {
      DVECTOR3 dv3Result = { dX - dp3Other.dX, dY - dp3Other.dY, dZ - dp3Other.dZ };

      return dv3Result;
   }

   DPOINT3 DPOINT3::operator+ (const DVECTOR3& dv3Offset) const
   {
      DPOINT3 dp3Result = { dX + dv3Offset.dX, dY + dv3Offset.dY, dZ + dv3Offset.dZ };

      return dp3Result;
   }

   DPOINT3 DPOINT3::operator- (const DVECTOR3& dv3Offset) const
   {
      DPOINT3 dp3Result = { dX - dv3Offset.dX, dY - dv3Offset.dY, dZ - dv3Offset.dZ };

      return dp3Result;
   }

   DPOINT3& DPOINT3::operator+= (const DVECTOR3& dv3Offset)
   {
      dX += dv3Offset.dX;
      dY += dv3Offset.dY;
      dZ += dv3Offset.dZ;

      return *this;
   }

   DPOINT3& DPOINT3::operator-= (const DVECTOR3& dv3Offset)
   {
      dX -= dv3Offset.dX;
      dY -= dv3Offset.dY;
      dZ -= dv3Offset.dZ;

      return *this;
   }

   double DPOINT3::Distance (const DPOINT3& dp3Other) const
   {
      return (*this - dp3Other).Length ();
   }

   double DPOINT3::Distance_Squared (const DPOINT3& dp3Other) const
   {
      return (*this - dp3Other).Length_Squared ();
   }

   DPOINT3 DPOINT3::Interpolate (const DPOINT3& dp3Target, double dT) const
   {
      DPOINT3 dp3Result = { dX + (dp3Target.dX - dX) * dT, dY + (dp3Target.dY - dY) * dT, dZ + (dp3Target.dZ - dZ) * dT };

      return dp3Result;
   }

   DVECTOR3 DPOINT3::Vector () const
   {
      DVECTOR3 dv3Result = { dX, dY, dZ };

      return dv3Result;
   }

   DPOINT4 DPOINT3::Homogeneous () const
   {
      DPOINT4 dp4Result = { dX, dY, dZ, 1.0 };

      return dp4Result;
   }

   // Only meaningful for a 2D point in homogeneous form. A zero z (a point at
   // infinity) is returned undivided.
   DPOINT2 DPOINT3::Cartesian () const
   {
      DPOINT2 dp2Result = { dX, dY };

      if (dZ != 0.0)
      {
         dp2Result.dX /= dZ;
         dp2Result.dY /= dZ;
      }

      return dp2Result;
   }

   /****************************************************************************************************************************
   **                                                         DPOINT4                                                         **
   ****************************************************************************************************************************/

   DVECTOR4 DPOINT4::operator- (const DPOINT4& dp4Other) const
   {
      DVECTOR4 dv4Result = { dX - dp4Other.dX, dY - dp4Other.dY, dZ - dp4Other.dZ, dW - dp4Other.dW };

      return dv4Result;
   }

   DPOINT4 DPOINT4::operator+ (const DVECTOR4& dv4Offset) const
   {
      DPOINT4 dp4Result = { dX + dv4Offset.dX, dY + dv4Offset.dY, dZ + dv4Offset.dZ, dW + dv4Offset.dW };

      return dp4Result;
   }

   DPOINT4 DPOINT4::operator- (const DVECTOR4& dv4Offset) const
   {
      DPOINT4 dp4Result = { dX - dv4Offset.dX, dY - dv4Offset.dY, dZ - dv4Offset.dZ, dW - dv4Offset.dW };

      return dp4Result;
   }

   DPOINT4& DPOINT4::operator+= (const DVECTOR4& dv4Offset)
   {
      dX += dv4Offset.dX;
      dY += dv4Offset.dY;
      dZ += dv4Offset.dZ;
      dW += dv4Offset.dW;

      return *this;
   }

   DPOINT4& DPOINT4::operator-= (const DVECTOR4& dv4Offset)
   {
      dX -= dv4Offset.dX;
      dY -= dv4Offset.dY;
      dZ -= dv4Offset.dZ;
      dW -= dv4Offset.dW;

      return *this;
   }

   double DPOINT4::Distance (const DPOINT4& dp4Other) const
   {
      return (*this - dp4Other).Length ();
   }

   double DPOINT4::Distance_Squared (const DPOINT4& dp4Other) const
   {
      return (*this - dp4Other).Length_Squared ();
   }

   DPOINT4 DPOINT4::Interpolate (const DPOINT4& dp4Target, double dT) const
   {
      DPOINT4 dp4Result = { dX + (dp4Target.dX - dX) * dT, dY + (dp4Target.dY - dY) * dT, dZ + (dp4Target.dZ - dZ) * dT, dW + (dp4Target.dW - dW) * dT };

      return dp4Result;
   }

   // The offset from the origin (0, 0, 0, 1), so w drops to 0.
   DVECTOR4 DPOINT4::Vector () const
   {
      DVECTOR4 dv4Result = { dX, dY, dZ, dW - 1.0 };

      return dv4Result;
   }

   // A zero w (a point at infinity) is returned undivided.
   DPOINT3 DPOINT4::Cartesian () const
   {
      DPOINT3 dp3Result = { dX, dY, dZ };

      if (dW != 0.0)
      {
         dp3Result.dX /= dW;
         dp3Result.dY /= dW;
         dp3Result.dZ /= dW;
      }

      return dp3Result;
   }

   /****************************************************************************************************************************
   **                                                         DVECTOR2                                                        **
   ****************************************************************************************************************************/

   DVECTOR2 DVECTOR2::operator+ (const DVECTOR2& dv2Other) const
   {
      DVECTOR2 dv2Result = { dX + dv2Other.dX, dY + dv2Other.dY };

      return dv2Result;
   }

   DVECTOR2 DVECTOR2::operator- (const DVECTOR2& dv2Other) const
   {
      DVECTOR2 dv2Result = { dX - dv2Other.dX, dY - dv2Other.dY };

      return dv2Result;
   }

   DVECTOR2 DVECTOR2::operator- () const
   {
      DVECTOR2 dv2Result = { -dX, -dY };

      return dv2Result;
   }

   DVECTOR2 DVECTOR2::operator* (double dScale) const
   {
      DVECTOR2 dv2Result = { dX * dScale, dY * dScale };

      return dv2Result;
   }

   DVECTOR2 DVECTOR2::operator/ (double dScale) const
   {
      DVECTOR2 dv2Result = { dX / dScale, dY / dScale };

      return dv2Result;
   }

   DVECTOR2& DVECTOR2::operator+= (const DVECTOR2& dv2Other)
   {
      dX += dv2Other.dX;
      dY += dv2Other.dY;

      return *this;
   }

   DVECTOR2& DVECTOR2::operator-= (const DVECTOR2& dv2Other)
   {
      dX -= dv2Other.dX;
      dY -= dv2Other.dY;

      return *this;
   }

   DVECTOR2& DVECTOR2::operator*= (double dScale)
   {
      dX *= dScale;
      dY *= dScale;

      return *this;
   }

   DVECTOR2& DVECTOR2::operator/= (double dScale)
   {
      dX /= dScale;
      dY /= dScale;

      return *this;
   }

   double DVECTOR2::Dot (const DVECTOR2& dv2Other) const
   {
      return dX * dv2Other.dX + dY * dv2Other.dY;
   }

   // The z of the 3D cross product: the signed area of the parallelogram.
   double DVECTOR2::Cross (const DVECTOR2& dv2Other) const
   {
      return dX * dv2Other.dY - dY * dv2Other.dX;
   }

   double DVECTOR2::Length () const
   {
      return std::sqrt (Length_Squared ());
   }

   double DVECTOR2::Length_Squared () const
   {
      return Dot (*this);
   }

   // A zero vector stays zero.
   DVECTOR2 DVECTOR2::Unit () const
   {
      DVECTOR2 dv2Result = *this;
      double   dLength   = Length ();

      if (dLength > 0.0)
         dv2Result /= dLength;

      return dv2Result;
   }

   // Unsigned, 0 to PI.
   double DVECTOR2::Angle (const DVECTOR2& dv2Other) const
   {
      return std::atan2 (std::fabs (Cross (dv2Other)), Dot (dv2Other));
   }

   // A quarter turn counterclockwise.
   DVECTOR2 DVECTOR2::Perpendicular () const
   {
      DVECTOR2 dv2Result = { -dY, dX };

      return dv2Result;
   }

   // The part along dv2Onto; zero when dv2Onto is zero.
   DVECTOR2 DVECTOR2::Project (const DVECTOR2& dv2Onto) const
   {
      DVECTOR2 dv2Result       = { 0.0, 0.0 };
      double   dLength_Squared = dv2Onto.Length_Squared ();

      if (dLength_Squared > 0.0)
         dv2Result = dv2Onto * (Dot (dv2Onto) / dLength_Squared);

      return dv2Result;
   }

   // The part across dv2From.
   DVECTOR2 DVECTOR2::Reject (const DVECTOR2& dv2From) const
   {
      return *this - Project (dv2From);
   }

   // Mirrored across the line whose normal is dv2Normal.
   DVECTOR2 DVECTOR2::Reflect (const DVECTOR2& dv2Normal) const
   {
      return *this - Project (dv2Normal) * 2.0;
   }

   DVECTOR2 DVECTOR2::Interpolate (const DVECTOR2& dv2Target, double dT) const
   {
      return *this + (dv2Target - *this) * dT;
   }

   DPOINT2 DVECTOR2::Point () const
   {
      DPOINT2 dp2Result = { dX, dY };

      return dp2Result;
   }

   DVECTOR3 DVECTOR2::Homogeneous () const
   {
      DVECTOR3 dv3Result = { dX, dY, 0.0 };

      return dv3Result;
   }

   /****************************************************************************************************************************
   **                                                         DVECTOR3                                                        **
   ****************************************************************************************************************************/

   DVECTOR3 DVECTOR3::operator+ (const DVECTOR3& dv3Other) const
   {
      DVECTOR3 dv3Result = { dX + dv3Other.dX, dY + dv3Other.dY, dZ + dv3Other.dZ };

      return dv3Result;
   }

   DVECTOR3 DVECTOR3::operator- (const DVECTOR3& dv3Other) const
   {
      DVECTOR3 dv3Result = { dX - dv3Other.dX, dY - dv3Other.dY, dZ - dv3Other.dZ };

      return dv3Result;
   }

   DVECTOR3 DVECTOR3::operator- () const
   {
      DVECTOR3 dv3Result = { -dX, -dY, -dZ };

      return dv3Result;
   }

   DVECTOR3 DVECTOR3::operator* (double dScale) const
   {
      DVECTOR3 dv3Result = { dX * dScale, dY * dScale, dZ * dScale };

      return dv3Result;
   }

   DVECTOR3 DVECTOR3::operator/ (double dScale) const
   {
      DVECTOR3 dv3Result = { dX / dScale, dY / dScale, dZ / dScale };

      return dv3Result;
   }

   DVECTOR3& DVECTOR3::operator+= (const DVECTOR3& dv3Other)
   {
      dX += dv3Other.dX;
      dY += dv3Other.dY;
      dZ += dv3Other.dZ;

      return *this;
   }

   DVECTOR3& DVECTOR3::operator-= (const DVECTOR3& dv3Other)
   {
      dX -= dv3Other.dX;
      dY -= dv3Other.dY;
      dZ -= dv3Other.dZ;

      return *this;
   }

   DVECTOR3& DVECTOR3::operator*= (double dScale)
   {
      dX *= dScale;
      dY *= dScale;
      dZ *= dScale;

      return *this;
   }

   DVECTOR3& DVECTOR3::operator/= (double dScale)
   {
      dX /= dScale;
      dY /= dScale;
      dZ /= dScale;

      return *this;
   }

   double DVECTOR3::Dot (const DVECTOR3& dv3Other) const
   {
      return dX * dv3Other.dX + dY * dv3Other.dY + dZ * dv3Other.dZ;
   }

   DVECTOR3 DVECTOR3::Cross (const DVECTOR3& dv3Other) const
   {
      DVECTOR3 dv3Result = { dY * dv3Other.dZ - dZ * dv3Other.dY, dZ * dv3Other.dX - dX * dv3Other.dZ, dX * dv3Other.dY - dY * dv3Other.dX };

      return dv3Result;
   }

   double DVECTOR3::Length () const
   {
      return std::sqrt (Length_Squared ());
   }

   double DVECTOR3::Length_Squared () const
   {
      return Dot (*this);
   }

   // A zero vector stays zero.
   DVECTOR3 DVECTOR3::Unit () const
   {
      DVECTOR3 dv3Result = *this;
      double   dLength   = Length ();

      if (dLength > 0.0)
         dv3Result /= dLength;

      return dv3Result;
   }

   // Unsigned, 0 to PI.
   double DVECTOR3::Angle (const DVECTOR3& dv3Other) const
   {
      return std::atan2 (Cross (dv3Other).Length (), Dot (dv3Other));
   }

   // A unit vector at right angles to this one, crossed with the axis it lies
   // least along; zero when this is zero.
   DVECTOR3 DVECTOR3::Perpendicular () const
   {
      DVECTOR3 dv3Axis = { 0.0, 0.0, 1.0 };
      double   dX_Abs  = std::fabs (dX);
      double   dY_Abs  = std::fabs (dY);
      double   dZ_Abs  = std::fabs (dZ);

      if (dX_Abs <= dY_Abs  &&  dX_Abs <= dZ_Abs)
         dv3Axis = { 1.0, 0.0, 0.0 };
      else if (dY_Abs <= dZ_Abs)
         dv3Axis = { 0.0, 1.0, 0.0 };

      return Cross (dv3Axis).Unit ();
   }

   // The part along dv3Onto; zero when dv3Onto is zero.
   DVECTOR3 DVECTOR3::Project (const DVECTOR3& dv3Onto) const
   {
      DVECTOR3 dv3Result       = { 0.0, 0.0, 0.0 };
      double   dLength_Squared = dv3Onto.Length_Squared ();

      if (dLength_Squared > 0.0)
         dv3Result = dv3Onto * (Dot (dv3Onto) / dLength_Squared);

      return dv3Result;
   }

   // The part across dv3From.
   DVECTOR3 DVECTOR3::Reject (const DVECTOR3& dv3From) const
   {
      return *this - Project (dv3From);
   }

   // Mirrored across the plane whose normal is dv3Normal.
   DVECTOR3 DVECTOR3::Reflect (const DVECTOR3& dv3Normal) const
   {
      return *this - Project (dv3Normal) * 2.0;
   }

   DVECTOR3 DVECTOR3::Interpolate (const DVECTOR3& dv3Target, double dT) const
   {
      return *this + (dv3Target - *this) * dT;
   }

   DPOINT3 DVECTOR3::Point () const
   {
      DPOINT3 dp3Result = { dX, dY, dZ };

      return dp3Result;
   }

   DVECTOR4 DVECTOR3::Homogeneous () const
   {
      DVECTOR4 dv4Result = { dX, dY, dZ, 0.0 };

      return dv4Result;
   }

   // Only meaningful for a 2D vector in homogeneous form (z = 0).
   DVECTOR2 DVECTOR3::Cartesian () const
   {
      DVECTOR2 dv2Result = { dX, dY };

      return dv2Result;
   }

   /****************************************************************************************************************************
   **                                                         DVECTOR4                                                        **
   ****************************************************************************************************************************/

   DVECTOR4 DVECTOR4::operator+ (const DVECTOR4& dv4Other) const
   {
      DVECTOR4 dv4Result = { dX + dv4Other.dX, dY + dv4Other.dY, dZ + dv4Other.dZ, dW + dv4Other.dW };

      return dv4Result;
   }

   DVECTOR4 DVECTOR4::operator- (const DVECTOR4& dv4Other) const
   {
      DVECTOR4 dv4Result = { dX - dv4Other.dX, dY - dv4Other.dY, dZ - dv4Other.dZ, dW - dv4Other.dW };

      return dv4Result;
   }

   DVECTOR4 DVECTOR4::operator- () const
   {
      DVECTOR4 dv4Result = { -dX, -dY, -dZ, -dW };

      return dv4Result;
   }

   DVECTOR4 DVECTOR4::operator* (double dScale) const
   {
      DVECTOR4 dv4Result = { dX * dScale, dY * dScale, dZ * dScale, dW * dScale };

      return dv4Result;
   }

   DVECTOR4 DVECTOR4::operator/ (double dScale) const
   {
      DVECTOR4 dv4Result = { dX / dScale, dY / dScale, dZ / dScale, dW / dScale };

      return dv4Result;
   }

   DVECTOR4& DVECTOR4::operator+= (const DVECTOR4& dv4Other)
   {
      dX += dv4Other.dX;
      dY += dv4Other.dY;
      dZ += dv4Other.dZ;
      dW += dv4Other.dW;

      return *this;
   }

   DVECTOR4& DVECTOR4::operator-= (const DVECTOR4& dv4Other)
   {
      dX -= dv4Other.dX;
      dY -= dv4Other.dY;
      dZ -= dv4Other.dZ;
      dW -= dv4Other.dW;

      return *this;
   }

   DVECTOR4& DVECTOR4::operator*= (double dScale)
   {
      dX *= dScale;
      dY *= dScale;
      dZ *= dScale;
      dW *= dScale;

      return *this;
   }

   DVECTOR4& DVECTOR4::operator/= (double dScale)
   {
      dX /= dScale;
      dY /= dScale;
      dZ /= dScale;
      dW /= dScale;

      return *this;
   }

   double DVECTOR4::Dot (const DVECTOR4& dv4Other) const
   {
      return dX * dv4Other.dX + dY * dv4Other.dY + dZ * dv4Other.dZ + dW * dv4Other.dW;
   }

   double DVECTOR4::Length () const
   {
      return std::sqrt (Length_Squared ());
   }

   double DVECTOR4::Length_Squared () const
   {
      return Dot (*this);
   }

   // A zero vector stays zero.
   DVECTOR4 DVECTOR4::Unit () const
   {
      DVECTOR4 dv4Result = *this;
      double   dLength   = Length ();

      if (dLength > 0.0)
         dv4Result /= dLength;

      return dv4Result;
   }

   DVECTOR4 DVECTOR4::Interpolate (const DVECTOR4& dv4Target, double dT) const
   {
      return *this + (dv4Target - *this) * dT;
   }

   // The origin (0, 0, 0, 1) moved by this vector, so w rises to 1.
   DPOINT4 DVECTOR4::Point () const
   {
      DPOINT4 dp4Result = { dX, dY, dZ, dW + 1.0 };

      return dp4Result;
   }

   DVECTOR3 DVECTOR4::Cartesian () const
   {
      DVECTOR3 dv3Result = { dX, dY, dZ };

      return dv3Result;
   }

   /****************************************************************************************************************************
   **                                                        DDIAGONAL2                                                       **
   ****************************************************************************************************************************/

   DDIAGONAL2 DDIAGONAL2::operator* (const DDIAGONAL2& dd2Other) const
   {
      DDIAGONAL2 dd2Result = { dX * dd2Other.dX, dY * dd2Other.dY };

      return dd2Result;
   }

   DVECTOR2 DDIAGONAL2::operator* (const DVECTOR2& dv2Direction) const
   {
      DVECTOR2 dv2Result = { dX * dv2Direction.dX, dY * dv2Direction.dY };

      return dv2Result;
   }

   DPOINT2 DDIAGONAL2::operator* (const DPOINT2& dp2Location) const
   {
      DPOINT2 dp2Result = { dX * dp2Location.dX, dY * dp2Location.dY };

      return dp2Result;
   }

   DDIAGONAL2& DDIAGONAL2::operator*= (const DDIAGONAL2& dd2Other)
   {
      dX *= dd2Other.dX;
      dY *= dd2Other.dY;

      return *this;
   }

   // A zero axis stays zero (the pseudo-inverse), so a flattened axis never
   // becomes infinite.
   DDIAGONAL2 DDIAGONAL2::Inverse () const
   {
      DDIAGONAL2 dd2Result = { 0.0, 0.0 };

      if (dX != 0.0)
         dd2Result.dX = 1.0 / dX;
      if (dY != 0.0)
         dd2Result.dY = 1.0 / dY;

      return dd2Result;
   }

   double DDIAGONAL2::Determinant () const
   {
      return dX * dY;
   }

   double DDIAGONAL2::Maximum () const
   {
      return std::fmax (dX, dY);
   }

   double DDIAGONAL2::Minimum () const
   {
      return std::fmin (dX, dY);
   }

   DDIAGONAL3 DDIAGONAL2::Homogeneous () const
   {
      DDIAGONAL3 dd3Result = { dX, dY, 1.0 };

      return dd3Result;
   }

   DDIAGONAL2 DDIAGONAL2::Identity ()
   {
      DDIAGONAL2 dd2Result = { 1.0, 1.0 };

      return dd2Result;
   }

   /****************************************************************************************************************************
   **                                                        DDIAGONAL3                                                       **
   ****************************************************************************************************************************/

   DDIAGONAL3 DDIAGONAL3::operator* (const DDIAGONAL3& dd3Other) const
   {
      DDIAGONAL3 dd3Result = { dX * dd3Other.dX, dY * dd3Other.dY, dZ * dd3Other.dZ };

      return dd3Result;
   }

   DVECTOR3 DDIAGONAL3::operator* (const DVECTOR3& dv3Direction) const
   {
      DVECTOR3 dv3Result = { dX * dv3Direction.dX, dY * dv3Direction.dY, dZ * dv3Direction.dZ };

      return dv3Result;
   }

   DPOINT3 DDIAGONAL3::operator* (const DPOINT3& dp3Location) const
   {
      DPOINT3 dp3Result = { dX * dp3Location.dX, dY * dp3Location.dY, dZ * dp3Location.dZ };

      return dp3Result;
   }

   DDIAGONAL3& DDIAGONAL3::operator*= (const DDIAGONAL3& dd3Other)
   {
      dX *= dd3Other.dX;
      dY *= dd3Other.dY;
      dZ *= dd3Other.dZ;

      return *this;
   }

   // A zero axis stays zero (the pseudo-inverse), so a flattened axis never
   // becomes infinite.
   DDIAGONAL3 DDIAGONAL3::Inverse () const
   {
      DDIAGONAL3 dd3Result = { 0.0, 0.0, 0.0 };

      if (dX != 0.0)
         dd3Result.dX = 1.0 / dX;
      if (dY != 0.0)
         dd3Result.dY = 1.0 / dY;
      if (dZ != 0.0)
         dd3Result.dZ = 1.0 / dZ;

      return dd3Result;
   }

   double DDIAGONAL3::Determinant () const
   {
      return dX * dY * dZ;
   }

   double DDIAGONAL3::Maximum () const
   {
      return std::fmax (std::fmax (dX, dY), dZ);
   }

   double DDIAGONAL3::Minimum () const
   {
      return std::fmin (std::fmin (dX, dY), dZ);
   }

   DDIAGONAL4 DDIAGONAL3::Homogeneous () const
   {
      DDIAGONAL4 dd4Result = { dX, dY, dZ, 1.0 };

      return dd4Result;
   }

   // Only meaningful for a 2D diagonal in homogeneous form (z = 1).
   DDIAGONAL2 DDIAGONAL3::Cartesian () const
   {
      DDIAGONAL2 dd2Result = { dX, dY };

      return dd2Result;
   }

   DDIAGONAL3 DDIAGONAL3::Identity ()
   {
      DDIAGONAL3 dd3Result = { 1.0, 1.0, 1.0 };

      return dd3Result;
   }

   /****************************************************************************************************************************
   **                                                        DDIAGONAL4                                                       **
   ****************************************************************************************************************************/

   DDIAGONAL4 DDIAGONAL4::operator* (const DDIAGONAL4& dd4Other) const
   {
      DDIAGONAL4 dd4Result = { dX * dd4Other.dX, dY * dd4Other.dY, dZ * dd4Other.dZ, dW * dd4Other.dW };

      return dd4Result;
   }

   DVECTOR4 DDIAGONAL4::operator* (const DVECTOR4& dv4Direction) const
   {
      DVECTOR4 dv4Result = { dX * dv4Direction.dX, dY * dv4Direction.dY, dZ * dv4Direction.dZ, dW * dv4Direction.dW };

      return dv4Result;
   }

   DPOINT4 DDIAGONAL4::operator* (const DPOINT4& dp4Location) const
   {
      DPOINT4 dp4Result = { dX * dp4Location.dX, dY * dp4Location.dY, dZ * dp4Location.dZ, dW * dp4Location.dW };

      return dp4Result;
   }

   DDIAGONAL4& DDIAGONAL4::operator*= (const DDIAGONAL4& dd4Other)
   {
      dX *= dd4Other.dX;
      dY *= dd4Other.dY;
      dZ *= dd4Other.dZ;
      dW *= dd4Other.dW;

      return *this;
   }

   // A zero axis stays zero (the pseudo-inverse), so a flattened axis never
   // becomes infinite.
   DDIAGONAL4 DDIAGONAL4::Inverse () const
   {
      DDIAGONAL4 dd4Result = { 0.0, 0.0, 0.0, 0.0 };

      if (dX != 0.0)
         dd4Result.dX = 1.0 / dX;
      if (dY != 0.0)
         dd4Result.dY = 1.0 / dY;
      if (dZ != 0.0)
         dd4Result.dZ = 1.0 / dZ;
      if (dW != 0.0)
         dd4Result.dW = 1.0 / dW;

      return dd4Result;
   }

   double DDIAGONAL4::Determinant () const
   {
      return dX * dY * dZ * dW;
   }

   double DDIAGONAL4::Maximum () const
   {
      return std::fmax (std::fmax (dX, dY), std::fmax (dZ, dW));
   }

   double DDIAGONAL4::Minimum () const
   {
      return std::fmin (std::fmin (dX, dY), std::fmin (dZ, dW));
   }

   DDIAGONAL3 DDIAGONAL4::Cartesian () const
   {
      DDIAGONAL3 dd3Result = { dX, dY, dZ };

      return dd3Result;
   }

   DDIAGONAL4 DDIAGONAL4::Identity ()
   {
      DDIAGONAL4 dd4Result = { 1.0, 1.0, 1.0, 1.0 };

      return dd4Result;
   }

   /****************************************************************************************************************************
   **                                                          DQUAT4                                                         **
   ****************************************************************************************************************************/

   DQUAT4 DQUAT4::operator* (const DQUAT4& dq4Other) const
   {
      DQUAT4 dq4Result =
      {
         dW * dq4Other.dX + dX * dq4Other.dW + dY * dq4Other.dZ - dZ * dq4Other.dY,
         dW * dq4Other.dY - dX * dq4Other.dZ + dY * dq4Other.dW + dZ * dq4Other.dX,
         dW * dq4Other.dZ + dX * dq4Other.dY - dY * dq4Other.dX + dZ * dq4Other.dW,
         dW * dq4Other.dW - dX * dq4Other.dX - dY * dq4Other.dY - dZ * dq4Other.dZ,
      };

      return dq4Result;
   }

   DQUAT4& DQUAT4::operator*= (const DQUAT4& dq4Other)
   {
      *this = *this * dq4Other;

      return *this;
   }

   double DQUAT4::Dot (const DQUAT4& dq4Other) const
   {
      return dX * dq4Other.dX + dY * dq4Other.dY + dZ * dq4Other.dZ + dW * dq4Other.dW;
   }

   double DQUAT4::Length () const
   {
      return std::sqrt (Length_Squared ());
   }

   double DQUAT4::Length_Squared () const
   {
      return Dot (*this);
   }

   // A zero quaternion becomes the identity, the only rotation it can stand for.
   DQUAT4 DQUAT4::Unit () const
   {
      DQUAT4 dq4Result = Identity ();
      double dLength   = Length ();

      if (dLength > 0.0)
         dq4Result = { dX / dLength, dY / dLength, dZ / dLength, dW / dLength };

      return dq4Result;
   }

   DQUAT4 DQUAT4::Conjugate () const
   {
      DQUAT4 dq4Result = { -dX, -dY, -dZ, dW };

      return dq4Result;
   }

   // For a unit quaternion this is the conjugate. A zero quaternion becomes the
   // identity.
   DQUAT4 DQUAT4::Inverse () const
   {
      DQUAT4 dq4Result       = Identity ();
      double dLength_Squared = Length_Squared ();

      if (dLength_Squared > 0.0)
         dq4Result = { -dX / dLength_Squared, -dY / dLength_Squared, -dZ / dLength_Squared, dW / dLength_Squared };

      return dq4Result;
   }

   // The identity has no axis, so it gives zero.
   DVECTOR3 DQUAT4::Axis () const
   {
      DVECTOR3 dv3Imaginary = { dX, dY, dZ };

      return dv3Imaginary.Unit ();
   }

   // 0 to 2 PI, about Axis ().
   double DQUAT4::Angle () const
   {
      DVECTOR3 dv3Imaginary = { dX, dY, dZ };

      return 2.0 * std::atan2 (dv3Imaginary.Length (), dW);
   }

   DVECTOR3 DQUAT4::Rotate (const DVECTOR3& dv3Direction) const
   {
      DVECTOR3 dv3Imaginary = { dX, dY, dZ };
      DVECTOR3 dv3Twist     = dv3Imaginary.Cross (dv3Direction) * 2.0;

      return dv3Direction + dv3Twist * dW + dv3Imaginary.Cross (dv3Twist);
   }

   // A point rotates about the origin.
   DPOINT3 DQUAT4::Rotate (const DPOINT3& dp3Location) const
   {
      return Rotate (dp3Location.Vector ()).Point ();
   }

   // Spherical interpolation along the shorter arc (q and -q are the same
   // rotation). Nearly equal rotations interpolate linearly, where the sine
   // in the spherical form would lose precision.
   DQUAT4 DQUAT4::Interpolate (const DQUAT4& dq4Target, double dT) const
   {
      DQUAT4 dq4Result;
      DQUAT4 dq4End    = dq4Target;
      double dDot      = Dot (dq4Target);

      if (dDot < 0.0)
      {
         dq4End = { -dq4Target.dX, -dq4Target.dY, -dq4Target.dZ, -dq4Target.dW };
         dDot = -dDot;
      }

      if (dDot > 0.9995)
      {
         dq4Result = { dX + (dq4End.dX - dX) * dT, dY + (dq4End.dY - dY) * dT, dZ + (dq4End.dZ - dZ) * dT, dW + (dq4End.dW - dW) * dT };
         dq4Result = dq4Result.Unit ();
      }
      else
      {
         double dTheta = std::acos (dDot);
         double dSin   = std::sin (dTheta);
         double dStart = std::sin ((1.0 - dT) * dTheta) / dSin;
         double dEnd   = std::sin (dT * dTheta) / dSin;

         dq4Result = { dX * dStart + dq4End.dX * dEnd, dY * dStart + dq4End.dY * dEnd, dZ * dStart + dq4End.dZ * dEnd, dW * dStart + dq4End.dW * dEnd };
      }

      return dq4Result;
   }

   DMATRIX33 DQUAT4::Matrix () const
   {
      return DMATRIX33::Rotation (*this);
   }

   DQUAT4 DQUAT4::Identity ()
   {
      DQUAT4 dq4Result = { 0.0, 0.0, 0.0, 1.0 };

      return dq4Result;
   }

   // The axis need not be unit length.
   DQUAT4 DQUAT4::Axis_Angle (const DVECTOR3& dv3Axis, double dAngle)
   {
      DVECTOR3 dv3Axis_Unit = dv3Axis.Unit ();
      double   dSin         = std::sin (dAngle * 0.5);
      DQUAT4   dq4Result    = { dv3Axis_Unit.dX * dSin, dv3Axis_Unit.dY * dSin, dv3Axis_Unit.dZ * dSin, std::cos (dAngle * 0.5) };

      return dq4Result;
   }

   // The shortest rotation turning one direction onto another. Opposite
   // directions have no unique shortest arc, so they take a half turn about an
   // axis perpendicular to the start.
   DQUAT4 DQUAT4::Arc (const DVECTOR3& dv3From, const DVECTOR3& dv3To)
   {
      DQUAT4   dq4Result;
      DVECTOR3 dv3From_Unit = dv3From.Unit ();
      DVECTOR3 dv3To_Unit   = dv3To.Unit ();
      double   dDot         = dv3From_Unit.Dot (dv3To_Unit);

      if (dDot < -0.999999)
      {
         DVECTOR3 dv3Axis = dv3From_Unit.Perpendicular ();

         dq4Result = { dv3Axis.dX, dv3Axis.dY, dv3Axis.dZ, 0.0 };
      }
      else
      {
         DVECTOR3 dv3Cross = dv3From_Unit.Cross (dv3To_Unit);
         double   dW_Twice = std::sqrt ((1.0 + dDot) * 2.0);

         dq4Result = { dv3Cross.dX / dW_Twice, dv3Cross.dY / dW_Twice, dv3Cross.dZ / dW_Twice, dW_Twice * 0.5 };
      }

      return dq4Result;
   }

   // A zero dv3AxisX gives the identity. A dv3AxisZ along dv3AxisX (or zero)
   // leaves the roll about dv3AxisX unchosen, so any perpendicular serves.
   DQUAT4 DQUAT4::Basis (const DVECTOR3& dv3AxisX, const DVECTOR3& dv3AxisZ)
   {
      DQUAT4   dq4Result = Identity ();
      DVECTOR3 dv3X      = dv3AxisX.Unit ();

      if (dv3X.Length_Squared () > 0.0)
      {
         DVECTOR3   dv3Y     = dv3AxisZ.Cross (dv3X).Unit ();
         DDIAGONAL3 dd3Scale;

         if (dv3Y.Length_Squared () == 0.0)
            dv3Y = dv3X.Perpendicular ();

         DMATRIX33::Basis (dv3X, dv3Y, dv3X.Cross (dv3Y)).Decompose (dq4Result, dd3Scale);
      }

      return dq4Result;
   }
}
