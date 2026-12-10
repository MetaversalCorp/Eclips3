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
#include <limits>

namespace ECLIPS3
{
   /****************************************************************************************************************************
   **                                                         DSPHERE4                                                        **
   ****************************************************************************************************************************/

   bool DSPHERE4::IsEmpty () const
   {
      return dRadius < 0.0;
   }

   bool DSPHERE4::Contains (const DPOINT3& dp3Location) const
   {
      return !IsEmpty ()  &&  dp3Center.Distance_Squared (dp3Location) <= dRadius * dRadius;
   }

   bool DSPHERE4::Intersects (const DSPHERE4& ds4Other) const
   {
      return !IsEmpty ()  &&  !ds4Other.IsEmpty ()  &&  dp3Center.Distance (ds4Other.dp3Center) <= dRadius + ds4Other.dRadius;
   }

   // The smallest sphere holding this one and the point.
   DSPHERE4 DSPHERE4::Extend (const DPOINT3& dp3Location) const
   {
      DSPHERE4 ds4Result = *this;

      if (IsEmpty ())
         ds4Result = { dp3Location, 0.0 };
      else
      {
         double dDistance = dp3Center.Distance (dp3Location);

         if (dDistance > dRadius)
         {
            ds4Result.dRadius = (dRadius + dDistance) * 0.5;
            ds4Result.dp3Center = dp3Center + (dp3Location - dp3Center) * ((ds4Result.dRadius - dRadius) / dDistance);
         }
      }

      return ds4Result;
   }

   // The smallest sphere holding both.
   DSPHERE4 DSPHERE4::Extend (const DSPHERE4& ds4Other) const
   {
      DSPHERE4 ds4Result = *this;

      if (IsEmpty ())
         ds4Result = ds4Other;
      else if (!ds4Other.IsEmpty ())
      {
         double dDistance = dp3Center.Distance (ds4Other.dp3Center);

         if (dDistance + dRadius <= ds4Other.dRadius)
            ds4Result = ds4Other;
         else if (dDistance + ds4Other.dRadius > dRadius)
         {
            ds4Result.dRadius = (dDistance + dRadius + ds4Other.dRadius) * 0.5;
            ds4Result.dp3Center = dp3Center + (ds4Other.dp3Center - dp3Center) * ((ds4Result.dRadius - dRadius) / dDistance);
         }
      }

      return ds4Result;
   }

   // A sphere under a non-uniform scale is an ellipsoid; this is the sphere
   // around it, sized by the longest axis.
   DSPHERE4 DSPHERE4::Transform (const DMATRIX44& dm44Transform) const
   {
      DSPHERE4 ds4Result = *this;

      if (!IsEmpty ())
      {
         double dStretch = std::fmax (std::fmax (dm44Transform.Column (0).Cartesian ().Length (), dm44Transform.Column (1).Cartesian ().Length ()), dm44Transform.Column (2).Cartesian ().Length ());

         ds4Result = { dm44Transform * dp3Center, dRadius * dStretch };
      }

      return ds4Result;
   }

   DBOX6 DSPHERE4::Box () const
   {
      DBOX6 db6Result = DBOX6::Empty ();

      if (!IsEmpty ())
         db6Result = DBOX6::Centered (dp3Center, DDIAGONAL3 { dRadius, dRadius, dRadius });

      return db6Result;
   }

   DELLIPSOID6 DSPHERE4::Ellipsoid () const
   {
      DELLIPSOID6 de6Result = DELLIPSOID6::Empty ();

      if (!IsEmpty ())
         de6Result = { dp3Center, DDIAGONAL3 { dRadius, dRadius, dRadius } };

      return de6Result;
   }

   DSPHERE4 DSPHERE4::Empty ()
   {
      DSPHERE4 ds4Result = { { 0.0, 0.0, 0.0 }, -1.0 };

      return ds4Result;
   }

   /****************************************************************************************************************************
   **                                                       DELLIPSOID6                                                       **
   ****************************************************************************************************************************/

   // Offset over radius. A flat axis (radius 0) admits only a zero offset;
   // anything else along it is infinitely far out.
   static double Ratio (double dOffset, double dRadius)
   {
      double dResult = 0.0;

      if (dOffset != 0.0)
         dResult = (dRadius != 0.0) ? dOffset / dRadius : std::numeric_limits<double>::infinity ();

      return dResult;
   }

   bool DELLIPSOID6::IsEmpty () const
   {
      return dd3Radius.dX < 0.0  ||  dd3Radius.dY < 0.0  ||  dd3Radius.dZ < 0.0;
   }

   bool DELLIPSOID6::Contains (const DPOINT3& dp3Location) const
   {
      return !IsEmpty ()  &&  Scale (dp3Location) <= 1.0;
   }

   double DELLIPSOID6::Scale (const DPOINT3& dp3Location) const
   {
      DVECTOR3 dv3Offset = dp3Location - dp3Center;
      DVECTOR3 dv3Ratio  = { Ratio (dv3Offset.dX, dd3Radius.dX), Ratio (dv3Offset.dY, dd3Radius.dY), Ratio (dv3Offset.dZ, dd3Radius.dZ) };

      return dv3Ratio.Length ();
   }

   // Zero for a zero direction, or one that runs along a flat axis.
   double DELLIPSOID6::Radius (const DVECTOR3& dv3Direction) const
   {
      double   dResult  = 0.0;
      DVECTOR3 dv3Unit  = dv3Direction.Unit ();
      DVECTOR3 dv3Ratio = { Ratio (dv3Unit.dX, dd3Radius.dX), Ratio (dv3Unit.dY, dd3Radius.dY), Ratio (dv3Unit.dZ, dd3Radius.dZ) };
      double   dLength  = dv3Ratio.Length ();

      if (dLength > 0.0)
         dResult = 1.0 / dLength;

      return dResult;
   }

   DPOINT3 DELLIPSOID6::Surface (const DVECTOR3& dv3Direction) const
   {
      return dp3Center + dv3Direction.Unit () * Radius (dv3Direction);
   }

   // The gradient of Scale: each offset over its radius squared.
   DVECTOR3 DELLIPSOID6::Normal (const DPOINT3& dp3Location) const
   {
      DVECTOR3 dv3Offset   = dp3Location - dp3Center;
      DVECTOR3 dv3Gradient = { Ratio (Ratio (dv3Offset.dX, dd3Radius.dX), dd3Radius.dX), Ratio (Ratio (dv3Offset.dY, dd3Radius.dY), dd3Radius.dY), Ratio (Ratio (dv3Offset.dZ, dd3Radius.dZ), dd3Radius.dZ) };

      return dv3Gradient.Unit ();
   }

   // At the centre every line through it applies; the shortest radius is the
   // nearest surface. Nothing is near an empty ellipsoid.
   double DELLIPSOID6::Distance_Radial (const DPOINT3& dp3Location) const
   {
      double   dResult   = std::numeric_limits<double>::infinity ();
      DVECTOR3 dv3Offset = dp3Location - dp3Center;
      double   dLength   = dv3Offset.Length ();

      if (!IsEmpty ())
         dResult = (dLength > 0.0) ? dLength - Radius (dv3Offset) : -dd3Radius.Minimum ();

      return dResult;
   }

   double DELLIPSOID6::Volume () const
   {
      double dResult = 0.0;

      if (!IsEmpty ())
         dResult = 4.0 / 3.0 * PI * dd3Radius.Determinant ();

      return dResult;
   }

   DBOX6 DELLIPSOID6::Box () const
   {
      DBOX6 db6Result = DBOX6::Empty ();

      if (!IsEmpty ())
         db6Result = DBOX6::Centered (dp3Center, dd3Radius);

      return db6Result;
   }

   DSPHERE4 DELLIPSOID6::Sphere () const
   {
      DSPHERE4 ds4Result = DSPHERE4::Empty ();

      if (!IsEmpty ())
         ds4Result = { dp3Center, dd3Radius.Maximum () };

      return ds4Result;
   }

   DELLIPSOID6 DELLIPSOID6::Empty ()
   {
      DELLIPSOID6 de6Result = { { 0.0, 0.0, 0.0 }, { -1.0, -1.0, -1.0 } };

      return de6Result;
   }

   /****************************************************************************************************************************
   **                                                          DBOX6                                                          **
   ****************************************************************************************************************************/

   bool DBOX6::IsEmpty () const
   {
      return dp3Minimum.dX > dp3Maximum.dX  ||  dp3Minimum.dY > dp3Maximum.dY  ||  dp3Minimum.dZ > dp3Maximum.dZ;
   }

   bool DBOX6::Contains (const DPOINT3& dp3Location) const
   {
      return dp3Location.dX >= dp3Minimum.dX  &&  dp3Location.dX <= dp3Maximum.dX
         &&  dp3Location.dY >= dp3Minimum.dY  &&  dp3Location.dY <= dp3Maximum.dY
         &&  dp3Location.dZ >= dp3Minimum.dZ  &&  dp3Location.dZ <= dp3Maximum.dZ;
   }

   bool DBOX6::Intersects (const DBOX6& db6Other) const
   {
      return dp3Minimum.dX <= db6Other.dp3Maximum.dX  &&  dp3Maximum.dX >= db6Other.dp3Minimum.dX
         &&  dp3Minimum.dY <= db6Other.dp3Maximum.dY  &&  dp3Maximum.dY >= db6Other.dp3Minimum.dY
         &&  dp3Minimum.dZ <= db6Other.dp3Maximum.dZ  &&  dp3Maximum.dZ >= db6Other.dp3Minimum.dZ;
   }

   DBOX6 DBOX6::Extend (const DPOINT3& dp3Location) const
   {
      DBOX6 db6Result =
      {
         { std::fmin (dp3Minimum.dX, dp3Location.dX), std::fmin (dp3Minimum.dY, dp3Location.dY), std::fmin (dp3Minimum.dZ, dp3Location.dZ) },
         { std::fmax (dp3Maximum.dX, dp3Location.dX), std::fmax (dp3Maximum.dY, dp3Location.dY), std::fmax (dp3Maximum.dZ, dp3Location.dZ) },
      };

      return db6Result;
   }

   DBOX6 DBOX6::Extend (const DBOX6& db6Other) const
   {
      DBOX6 db6Result =
      {
         { std::fmin (dp3Minimum.dX, db6Other.dp3Minimum.dX), std::fmin (dp3Minimum.dY, db6Other.dp3Minimum.dY), std::fmin (dp3Minimum.dZ, db6Other.dp3Minimum.dZ) },
         { std::fmax (dp3Maximum.dX, db6Other.dp3Maximum.dX), std::fmax (dp3Maximum.dY, db6Other.dp3Maximum.dY), std::fmax (dp3Maximum.dZ, db6Other.dp3Maximum.dZ) },
      };

      return db6Result;
   }

   // The axis-aligned box around the transformed box: each new half-width sums
   // the old ones, weighted by how far each axis turns onto it.
   DBOX6 DBOX6::Transform (const DMATRIX44& dm44Transform) const
   {
      DBOX6 db6Result = *this;

      if (!IsEmpty ())
      {
         DDIAGONAL3 dd3Half = Half ();
         DDIAGONAL3 dd3Half_New =
         {
            std::fabs (dm44Transform.Element (0, 0)) * dd3Half.dX + std::fabs (dm44Transform.Element (0, 1)) * dd3Half.dY + std::fabs (dm44Transform.Element (0, 2)) * dd3Half.dZ,
            std::fabs (dm44Transform.Element (1, 0)) * dd3Half.dX + std::fabs (dm44Transform.Element (1, 1)) * dd3Half.dY + std::fabs (dm44Transform.Element (1, 2)) * dd3Half.dZ,
            std::fabs (dm44Transform.Element (2, 0)) * dd3Half.dX + std::fabs (dm44Transform.Element (2, 1)) * dd3Half.dY + std::fabs (dm44Transform.Element (2, 2)) * dd3Half.dZ,
         };

         db6Result = Centered (dm44Transform * Center (), dd3Half_New);
      }

      return db6Result;
   }

   DPOINT3 DBOX6::Center () const
   {
      return dp3Minimum.Interpolate (dp3Maximum, 0.5);
   }

   DDIAGONAL3 DBOX6::Half () const
   {
      DDIAGONAL3 dd3Result = { (dp3Maximum.dX - dp3Minimum.dX) * 0.5, (dp3Maximum.dY - dp3Minimum.dY) * 0.5, (dp3Maximum.dZ - dp3Minimum.dZ) * 0.5 };

      return dd3Result;
   }

   DDIAGONAL3 DBOX6::Size () const
   {
      DDIAGONAL3 dd3Result = { dp3Maximum.dX - dp3Minimum.dX, dp3Maximum.dY - dp3Minimum.dY, dp3Maximum.dZ - dp3Minimum.dZ };

      return dd3Result;
   }

   DSPHERE4 DBOX6::Sphere () const
   {
      DSPHERE4 ds4Result = DSPHERE4::Empty ();

      if (!IsEmpty ())
         ds4Result = { Center (), dp3Minimum.Distance (dp3Maximum) * 0.5 };

      return ds4Result;
   }

   DBOX6 DBOX6::Empty ()
   {
      double dInfinity = std::numeric_limits<double>::infinity ();
      DBOX6  db6Result = { { dInfinity, dInfinity, dInfinity }, { -dInfinity, -dInfinity, -dInfinity } };

      return db6Result;
   }

   DBOX6 DBOX6::Centered (const DPOINT3& dp3Center, const DDIAGONAL3& dd3Half)
   {
      DVECTOR3 dv3Half   = { dd3Half.dX, dd3Half.dY, dd3Half.dZ };
      DBOX6    db6Result = { dp3Center - dv3Half, dp3Center + dv3Half };

      return db6Result;
   }

   /****************************************************************************************************************************
   **                                                          DRAY6                                                          **
   ****************************************************************************************************************************/

   // One axis of the slab test: narrows [dT_Near, dT_Far] to where the ray is
   // between the two planes. A ray parallel to them is either always between
   // or never.
   static bool Slab (double dOrigin, double dDirection, double dMinimum, double dMaximum, double& dT_Near, double& dT_Far)
   {
      bool bResult = true;

      if (dDirection == 0.0)
         bResult = dOrigin >= dMinimum  &&  dOrigin <= dMaximum;
      else
      {
         double dT_Minimum = (dMinimum - dOrigin) / dDirection;
         double dT_Maximum = (dMaximum - dOrigin) / dDirection;

         dT_Near = std::fmax (dT_Near, std::fmin (dT_Minimum, dT_Maximum));
         dT_Far = std::fmin (dT_Far, std::fmax (dT_Minimum, dT_Maximum));
      }

      return bResult;
   }

   DPOINT3 DRAY6::Point (double dT) const
   {
      return dp3Origin + dv3Direction * dT;
   }

   // The dT of the point on the ray nearest dp3Location.
   double DRAY6::Closest (const DPOINT3& dp3Location) const
   {
      double dT              = 0.0;
      double dLength_Squared = dv3Direction.Length_Squared ();

      if (dLength_Squared > 0.0)
         dT = std::fmax (0.0, (dp3Location - dp3Origin).Dot (dv3Direction) / dLength_Squared);

      return dT;
   }

   double DRAY6::Distance (const DPOINT3& dp3Location) const
   {
      return dp3Location.Distance (Point (Closest (dp3Location)));
   }

   bool DRAY6::Intersect (const DPLANE4& dl4Plane, double& dT) const
   {
      bool   bResult = false;
      double dFacing = dl4Plane.dv3Normal.Dot (dv3Direction);

      if (dFacing != 0.0)
      {
         double dT_Hit = (dl4Plane.dDistance - dl4Plane.dv3Normal.Dot (dp3Origin.Vector ())) / dFacing;

         if (dT_Hit >= 0.0)
         {
            dT = dT_Hit;
            bResult = true;
         }
      }

      return bResult;
   }

   bool DRAY6::Intersect (const DSPHERE4& ds4Sphere, double& dT) const
   {
      bool     bResult       = false;
      DVECTOR3 dv3Offset     = dp3Origin - ds4Sphere.dp3Center;
      double   dA            = dv3Direction.Length_Squared ();
      double   dB_Half       = dv3Offset.Dot (dv3Direction);
      double   dC            = dv3Offset.Length_Squared () - ds4Sphere.dRadius * ds4Sphere.dRadius;
      double   dDiscriminant = dB_Half * dB_Half - dA * dC;

      if (!ds4Sphere.IsEmpty ()  &&  dA > 0.0  &&  dDiscriminant >= 0.0)
      {
         double dRoot   = std::sqrt (dDiscriminant);
         double dT_Near = (-dB_Half - dRoot) / dA;
         double dT_Far  = (-dB_Half + dRoot) / dA;

         if (dT_Near >= 0.0)
         {
            dT = dT_Near;
            bResult = true;
         }
         else if (dT_Far >= 0.0)
         {
            dT = dT_Far;
            bResult = true;
         }
      }

      return bResult;
   }

   // Scaled so the ellipsoid becomes the unit sphere, which leaves dT
   // unchanged. A flat ellipsoid is never hit.
   bool DRAY6::Intersect (const DELLIPSOID6& de6Ellipsoid, double& dT) const
   {
      bool bResult = false;

      if (de6Ellipsoid.dd3Radius.dX > 0.0  &&  de6Ellipsoid.dd3Radius.dY > 0.0  &&  de6Ellipsoid.dd3Radius.dZ > 0.0)
      {
         DDIAGONAL3 dd3Inverse = de6Ellipsoid.dd3Radius.Inverse ();
         DRAY6      dr6Unit    = { (dd3Inverse * (dp3Origin - de6Ellipsoid.dp3Center)).Point (), dd3Inverse * dv3Direction };
         DSPHERE4   ds4Unit    = { { 0.0, 0.0, 0.0 }, 1.0 };

         bResult = dr6Unit.Intersect (ds4Unit, dT);
      }

      return bResult;
   }

   bool DRAY6::Intersect (const DBOX6& db6Box, double& dT) const
   {
      bool   bResult = false;
      double dT_Near = -std::numeric_limits<double>::infinity ();
      double dT_Far  = std::numeric_limits<double>::infinity ();

      if (Slab (dp3Origin.dX, dv3Direction.dX, db6Box.dp3Minimum.dX, db6Box.dp3Maximum.dX, dT_Near, dT_Far)
      &&  Slab (dp3Origin.dY, dv3Direction.dY, db6Box.dp3Minimum.dY, db6Box.dp3Maximum.dY, dT_Near, dT_Far)
      &&  Slab (dp3Origin.dZ, dv3Direction.dZ, db6Box.dp3Minimum.dZ, db6Box.dp3Maximum.dZ, dT_Near, dT_Far)
      &&  dT_Near <= dT_Far  &&  dT_Far >= 0.0)
      {
         dT = dT_Near >= 0.0 ? dT_Near : dT_Far;
         bResult = true;
      }

      return bResult;
   }

   DRAY6 DRAY6::Transform (const DMATRIX44& dm44Transform) const
   {
      DRAY6 dr6Result = { dm44Transform * dp3Origin, dm44Transform * dv3Direction };

      return dr6Result;
   }

   /****************************************************************************************************************************
   **                                                         DPLANE4                                                         **
   ****************************************************************************************************************************/

   double DPLANE4::Distance (const DPOINT3& dp3Location) const
   {
      return dv3Normal.Dot (dp3Location.Vector ()) - dDistance;
   }

   // The nearest point on the plane; the point itself when the normal is zero.
   DPOINT3 DPLANE4::Project (const DPOINT3& dp3Location) const
   {
      DPOINT3 dp3Result       = dp3Location;
      double  dLength_Squared = dv3Normal.Length_Squared ();

      if (dLength_Squared > 0.0)
         dp3Result = dp3Location - dv3Normal * (Distance (dp3Location) / dLength_Squared);

      return dp3Result;
   }

   DPLANE4 DPLANE4::Unit () const
   {
      DPLANE4 dl4Result = *this;
      double  dLength   = dv3Normal.Length ();

      if (dLength > 0.0)
         dl4Result = { dv3Normal / dLength, dDistance / dLength };

      return dl4Result;
   }

   // A normal does not move like a direction under a non-uniform scale: it
   // takes the inverse transpose. The result has a unit normal.
   DPLANE4 DPLANE4::Transform (const DMATRIX44& dm44Transform) const
   {
      DPLANE4 dl4Result       = *this;
      double  dLength_Squared = dv3Normal.Length_Squared ();

      if (dLength_Squared > 0.0)
      {
         DPOINT3  dp3On         = (dv3Normal * (dDistance / dLength_Squared)).Point ();
         DVECTOR3 dv3Normal_New = dm44Transform.Cartesian ().Inverse ().Transpose () * dv3Normal;

         dl4Result = Point_Normal (dm44Transform * dp3On, dv3Normal_New);
      }

      return dl4Result;
   }

   DPLANE4 DPLANE4::Point_Normal (const DPOINT3& dp3Location, const DVECTOR3& dv3Normal)
   {
      DVECTOR3 dv3Unit   = dv3Normal.Unit ();
      DPLANE4  dl4Result = { dv3Unit, dv3Unit.Dot (dp3Location.Vector ()) };

      return dl4Result;
   }

   // Counterclockwise A, B, C (seen from the front) face the normal toward the
   // viewer.
   DPLANE4 DPLANE4::Points (const DPOINT3& dp3A, const DPOINT3& dp3B, const DPOINT3& dp3C)
   {
      return Point_Normal (dp3A, (dp3B - dp3A).Cross (dp3C - dp3A));
   }
}
