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
   **                                                         FSPHERE4                                                        **
   ****************************************************************************************************************************/

   bool FSPHERE4::IsEmpty () const
   {
      return fRadius < 0.0f;
   }

   bool FSPHERE4::Contains (const FPOINT3& fp3Location) const
   {
      return !IsEmpty ()  &&  fp3Center.Distance_Squared (fp3Location) <= fRadius * fRadius;
   }

   bool FSPHERE4::Intersects (const FSPHERE4& fs4Other) const
   {
      return !IsEmpty ()  &&  !fs4Other.IsEmpty ()  &&  fp3Center.Distance (fs4Other.fp3Center) <= fRadius + fs4Other.fRadius;
   }

   // The smallest sphere holding this one and the point.
   FSPHERE4 FSPHERE4::Extend (const FPOINT3& fp3Location) const
   {
      FSPHERE4 fs4Result = *this;

      if (IsEmpty ())
         fs4Result = { fp3Location, 0.0f };
      else
      {
         float fDistance = fp3Center.Distance (fp3Location);

         if (fDistance > fRadius)
         {
            fs4Result.fRadius = (fRadius + fDistance) * 0.5f;
            fs4Result.fp3Center = fp3Center + (fp3Location - fp3Center) * ((fs4Result.fRadius - fRadius) / fDistance);
         }
      }

      return fs4Result;
   }

   // The smallest sphere holding both.
   FSPHERE4 FSPHERE4::Extend (const FSPHERE4& fs4Other) const
   {
      FSPHERE4 fs4Result = *this;

      if (IsEmpty ())
         fs4Result = fs4Other;
      else if (!fs4Other.IsEmpty ())
      {
         float fDistance = fp3Center.Distance (fs4Other.fp3Center);

         if (fDistance + fRadius <= fs4Other.fRadius)
            fs4Result = fs4Other;
         else if (fDistance + fs4Other.fRadius > fRadius)
         {
            fs4Result.fRadius = (fDistance + fRadius + fs4Other.fRadius) * 0.5f;
            fs4Result.fp3Center = fp3Center + (fs4Other.fp3Center - fp3Center) * ((fs4Result.fRadius - fRadius) / fDistance);
         }
      }

      return fs4Result;
   }

   // A sphere under a non-uniform scale is an ellipsoid; this is the sphere
   // around it, sized by the longest axis.
   FSPHERE4 FSPHERE4::Transform (const FMATRIX44& fm44Transform) const
   {
      FSPHERE4 fs4Result = *this;

      if (!IsEmpty ())
      {
         float fStretch = std::fmax (std::fmax (fm44Transform.Column (0).Cartesian ().Length (), fm44Transform.Column (1).Cartesian ().Length ()), fm44Transform.Column (2).Cartesian ().Length ());

         fs4Result = { fm44Transform * fp3Center, fRadius * fStretch };
      }

      return fs4Result;
   }

   FBOX6 FSPHERE4::Box () const
   {
      FBOX6 fb6Result = FBOX6::Empty ();

      if (!IsEmpty ())
         fb6Result = FBOX6::Centered (fp3Center, FDIAGONAL3 { fRadius, fRadius, fRadius });

      return fb6Result;
   }

   FELLIPSOID6 FSPHERE4::Ellipsoid () const
   {
      FELLIPSOID6 fe6Result = FELLIPSOID6::Empty ();

      if (!IsEmpty ())
         fe6Result = { fp3Center, FDIAGONAL3 { fRadius, fRadius, fRadius } };

      return fe6Result;
   }

   FSPHERE4 FSPHERE4::Empty ()
   {
      FSPHERE4 fs4Result = { { 0.0f, 0.0f, 0.0f }, -1.0f };

      return fs4Result;
   }

   /****************************************************************************************************************************
   **                                                       FELLIPSOID6                                                       **
   ****************************************************************************************************************************/

   // Offset over radius. A flat axis (radius 0) admits only a zero offset;
   // anything else along it is infinitely far out.
   static float Ratio (float fOffset, float fRadius)
   {
      float fResult = 0.0f;

      if (fOffset != 0.0f)
         fResult = (fRadius != 0.0f) ? fOffset / fRadius : std::numeric_limits<float>::infinity ();

      return fResult;
   }

   bool FELLIPSOID6::IsEmpty () const
   {
      return fd3Radius.fX < 0.0f  ||  fd3Radius.fY < 0.0f  ||  fd3Radius.fZ < 0.0f;
   }

   bool FELLIPSOID6::Contains (const FPOINT3& fp3Location) const
   {
      return !IsEmpty ()  &&  Scale (fp3Location) <= 1.0f;
   }

   float FELLIPSOID6::Scale (const FPOINT3& fp3Location) const
   {
      FVECTOR3 fv3Offset = fp3Location - fp3Center;
      FVECTOR3 fv3Ratio  = { Ratio (fv3Offset.fX, fd3Radius.fX), Ratio (fv3Offset.fY, fd3Radius.fY), Ratio (fv3Offset.fZ, fd3Radius.fZ) };

      return fv3Ratio.Length ();
   }

   // Zero for a zero direction, or one that runs along a flat axis.
   float FELLIPSOID6::Radius (const FVECTOR3& fv3Direction) const
   {
      float    fResult  = 0.0f;
      FVECTOR3 fv3Unit  = fv3Direction.Unit ();
      FVECTOR3 fv3Ratio = { Ratio (fv3Unit.fX, fd3Radius.fX), Ratio (fv3Unit.fY, fd3Radius.fY), Ratio (fv3Unit.fZ, fd3Radius.fZ) };
      float    fLength  = fv3Ratio.Length ();

      if (fLength > 0.0f)
         fResult = 1.0f / fLength;

      return fResult;
   }

   FPOINT3 FELLIPSOID6::Surface (const FVECTOR3& fv3Direction) const
   {
      return fp3Center + fv3Direction.Unit () * Radius (fv3Direction);
   }

   // The gradient of Scale: each offset over its radius squared.
   FVECTOR3 FELLIPSOID6::Normal (const FPOINT3& fp3Location) const
   {
      FVECTOR3 fv3Offset   = fp3Location - fp3Center;
      FVECTOR3 fv3Gradient = { Ratio (Ratio (fv3Offset.fX, fd3Radius.fX), fd3Radius.fX), Ratio (Ratio (fv3Offset.fY, fd3Radius.fY), fd3Radius.fY), Ratio (Ratio (fv3Offset.fZ, fd3Radius.fZ), fd3Radius.fZ) };

      return fv3Gradient.Unit ();
   }

   // At the centre every line through it applies; the shortest radius is the
   // nearest surface. Nothing is near an empty ellipsoid.
   float FELLIPSOID6::Distance_Radial (const FPOINT3& fp3Location) const
   {
      float    fResult   = std::numeric_limits<float>::infinity ();
      FVECTOR3 fv3Offset = fp3Location - fp3Center;
      float    fLength   = fv3Offset.Length ();

      if (!IsEmpty ())
         fResult = (fLength > 0.0f) ? fLength - Radius (fv3Offset) : -fd3Radius.Minimum ();

      return fResult;
   }

   float FELLIPSOID6::Volume () const
   {
      float fResult = 0.0f;

      if (!IsEmpty ())
         fResult = 4.0f / 3.0f * static_cast<float> (PI) * fd3Radius.Determinant ();

      return fResult;
   }

   FBOX6 FELLIPSOID6::Box () const
   {
      FBOX6 fb6Result = FBOX6::Empty ();

      if (!IsEmpty ())
         fb6Result = FBOX6::Centered (fp3Center, fd3Radius);

      return fb6Result;
   }

   FSPHERE4 FELLIPSOID6::Sphere () const
   {
      FSPHERE4 fs4Result = FSPHERE4::Empty ();

      if (!IsEmpty ())
         fs4Result = { fp3Center, fd3Radius.Maximum () };

      return fs4Result;
   }

   FELLIPSOID6 FELLIPSOID6::Empty ()
   {
      FELLIPSOID6 fe6Result = { { 0.0f, 0.0f, 0.0f }, { -1.0f, -1.0f, -1.0f } };

      return fe6Result;
   }

   /****************************************************************************************************************************
   **                                                          FBOX6                                                          **
   ****************************************************************************************************************************/

   bool FBOX6::IsEmpty () const
   {
      return fp3Minimum.fX > fp3Maximum.fX  ||  fp3Minimum.fY > fp3Maximum.fY  ||  fp3Minimum.fZ > fp3Maximum.fZ;
   }

   bool FBOX6::Contains (const FPOINT3& fp3Location) const
   {
      return fp3Location.fX >= fp3Minimum.fX  &&  fp3Location.fX <= fp3Maximum.fX
         &&  fp3Location.fY >= fp3Minimum.fY  &&  fp3Location.fY <= fp3Maximum.fY
         &&  fp3Location.fZ >= fp3Minimum.fZ  &&  fp3Location.fZ <= fp3Maximum.fZ;
   }

   bool FBOX6::Intersects (const FBOX6& fb6Other) const
   {
      return fp3Minimum.fX <= fb6Other.fp3Maximum.fX  &&  fp3Maximum.fX >= fb6Other.fp3Minimum.fX
         &&  fp3Minimum.fY <= fb6Other.fp3Maximum.fY  &&  fp3Maximum.fY >= fb6Other.fp3Minimum.fY
         &&  fp3Minimum.fZ <= fb6Other.fp3Maximum.fZ  &&  fp3Maximum.fZ >= fb6Other.fp3Minimum.fZ;
   }

   FBOX6 FBOX6::Extend (const FPOINT3& fp3Location) const
   {
      FBOX6 fb6Result =
      {
         { std::fmin (fp3Minimum.fX, fp3Location.fX), std::fmin (fp3Minimum.fY, fp3Location.fY), std::fmin (fp3Minimum.fZ, fp3Location.fZ) },
         { std::fmax (fp3Maximum.fX, fp3Location.fX), std::fmax (fp3Maximum.fY, fp3Location.fY), std::fmax (fp3Maximum.fZ, fp3Location.fZ) },
      };

      return fb6Result;
   }

   FBOX6 FBOX6::Extend (const FBOX6& fb6Other) const
   {
      FBOX6 fb6Result =
      {
         { std::fmin (fp3Minimum.fX, fb6Other.fp3Minimum.fX), std::fmin (fp3Minimum.fY, fb6Other.fp3Minimum.fY), std::fmin (fp3Minimum.fZ, fb6Other.fp3Minimum.fZ) },
         { std::fmax (fp3Maximum.fX, fb6Other.fp3Maximum.fX), std::fmax (fp3Maximum.fY, fb6Other.fp3Maximum.fY), std::fmax (fp3Maximum.fZ, fb6Other.fp3Maximum.fZ) },
      };

      return fb6Result;
   }

   // The axis-aligned box around the transformed box: each new half-width sums
   // the old ones, weighted by how far each axis turns onto it.
   FBOX6 FBOX6::Transform (const FMATRIX44& fm44Transform) const
   {
      FBOX6 fb6Result = *this;

      if (!IsEmpty ())
      {
         FDIAGONAL3 fd3Half = Half ();
         FDIAGONAL3 fd3Half_New =
         {
            std::fabs (fm44Transform.Element (0, 0)) * fd3Half.fX + std::fabs (fm44Transform.Element (0, 1)) * fd3Half.fY + std::fabs (fm44Transform.Element (0, 2)) * fd3Half.fZ,
            std::fabs (fm44Transform.Element (1, 0)) * fd3Half.fX + std::fabs (fm44Transform.Element (1, 1)) * fd3Half.fY + std::fabs (fm44Transform.Element (1, 2)) * fd3Half.fZ,
            std::fabs (fm44Transform.Element (2, 0)) * fd3Half.fX + std::fabs (fm44Transform.Element (2, 1)) * fd3Half.fY + std::fabs (fm44Transform.Element (2, 2)) * fd3Half.fZ,
         };

         fb6Result = Centered (fm44Transform * Center (), fd3Half_New);
      }

      return fb6Result;
   }

   FPOINT3 FBOX6::Center () const
   {
      return fp3Minimum.Interpolate (fp3Maximum, 0.5f);
   }

   FDIAGONAL3 FBOX6::Half () const
   {
      FDIAGONAL3 fd3Result = { (fp3Maximum.fX - fp3Minimum.fX) * 0.5f, (fp3Maximum.fY - fp3Minimum.fY) * 0.5f, (fp3Maximum.fZ - fp3Minimum.fZ) * 0.5f };

      return fd3Result;
   }

   FDIAGONAL3 FBOX6::Size () const
   {
      FDIAGONAL3 fd3Result = { fp3Maximum.fX - fp3Minimum.fX, fp3Maximum.fY - fp3Minimum.fY, fp3Maximum.fZ - fp3Minimum.fZ };

      return fd3Result;
   }

   FSPHERE4 FBOX6::Sphere () const
   {
      FSPHERE4 fs4Result = FSPHERE4::Empty ();

      if (!IsEmpty ())
         fs4Result = { Center (), fp3Minimum.Distance (fp3Maximum) * 0.5f };

      return fs4Result;
   }

   FBOX6 FBOX6::Empty ()
   {
      float fInfinity = std::numeric_limits<float>::infinity ();
      FBOX6 fb6Result = { { fInfinity, fInfinity, fInfinity }, { -fInfinity, -fInfinity, -fInfinity } };

      return fb6Result;
   }

   FBOX6 FBOX6::Centered (const FPOINT3& fp3Center, const FDIAGONAL3& fd3Half)
   {
      FVECTOR3 fv3Half   = { fd3Half.fX, fd3Half.fY, fd3Half.fZ };
      FBOX6    fb6Result = { fp3Center - fv3Half, fp3Center + fv3Half };

      return fb6Result;
   }

   /****************************************************************************************************************************
   **                                                          FRAY6                                                          **
   ****************************************************************************************************************************/

   // One axis of the slab test: narrows [fT_Near, fT_Far] to where the ray is
   // between the two planes. A ray parallel to them is either always between
   // or never.
   static bool Slab (float fOrigin, float fDirection, float fMinimum, float fMaximum, float& fT_Near, float& fT_Far)
   {
      bool bResult = true;

      if (fDirection == 0.0f)
         bResult = fOrigin >= fMinimum  &&  fOrigin <= fMaximum;
      else
      {
         float fT_Minimum = (fMinimum - fOrigin) / fDirection;
         float fT_Maximum = (fMaximum - fOrigin) / fDirection;

         fT_Near = std::fmax (fT_Near, std::fmin (fT_Minimum, fT_Maximum));
         fT_Far = std::fmin (fT_Far, std::fmax (fT_Minimum, fT_Maximum));
      }

      return bResult;
   }

   FPOINT3 FRAY6::Point (float fT) const
   {
      return fp3Origin + fv3Direction * fT;
   }

   // The fT of the point on the ray nearest fp3Location.
   float FRAY6::Closest (const FPOINT3& fp3Location) const
   {
      float fT              = 0.0f;
      float fLength_Squared = fv3Direction.Length_Squared ();

      if (fLength_Squared > 0.0f)
         fT = std::fmax (0.0f, (fp3Location - fp3Origin).Dot (fv3Direction) / fLength_Squared);

      return fT;
   }

   float FRAY6::Distance (const FPOINT3& fp3Location) const
   {
      return fp3Location.Distance (Point (Closest (fp3Location)));
   }

   bool FRAY6::Intersect (const FPLANE4& fl4Plane, float& fT) const
   {
      bool  bResult = false;
      float fFacing = fl4Plane.fv3Normal.Dot (fv3Direction);

      if (fFacing != 0.0f)
      {
         float fT_Hit = (fl4Plane.fDistance - fl4Plane.fv3Normal.Dot (fp3Origin.Vector ())) / fFacing;

         if (fT_Hit >= 0.0f)
         {
            fT = fT_Hit;
            bResult = true;
         }
      }

      return bResult;
   }

   bool FRAY6::Intersect (const FSPHERE4& fs4Sphere, float& fT) const
   {
      bool     bResult       = false;
      FVECTOR3 fv3Offset     = fp3Origin - fs4Sphere.fp3Center;
      float    fA            = fv3Direction.Length_Squared ();
      float    fB_Half       = fv3Offset.Dot (fv3Direction);
      float    fC            = fv3Offset.Length_Squared () - fs4Sphere.fRadius * fs4Sphere.fRadius;
      float    fDiscriminant = fB_Half * fB_Half - fA * fC;

      if (!fs4Sphere.IsEmpty ()  &&  fA > 0.0f  &&  fDiscriminant >= 0.0f)
      {
         float fRoot   = std::sqrt (fDiscriminant);
         float fT_Near = (-fB_Half - fRoot) / fA;
         float fT_Far  = (-fB_Half + fRoot) / fA;

         if (fT_Near >= 0.0f)
         {
            fT = fT_Near;
            bResult = true;
         }
         else if (fT_Far >= 0.0f)
         {
            fT = fT_Far;
            bResult = true;
         }
      }

      return bResult;
   }

   // Scaled so the ellipsoid becomes the unit sphere, which leaves fT
   // unchanged. A flat ellipsoid is never hit.
   bool FRAY6::Intersect (const FELLIPSOID6& fe6Ellipsoid, float& fT) const
   {
      bool bResult = false;

      if (fe6Ellipsoid.fd3Radius.fX > 0.0f  &&  fe6Ellipsoid.fd3Radius.fY > 0.0f  &&  fe6Ellipsoid.fd3Radius.fZ > 0.0f)
      {
         FDIAGONAL3 fd3Inverse = fe6Ellipsoid.fd3Radius.Inverse ();
         FRAY6      fr6Unit    = { (fd3Inverse * (fp3Origin - fe6Ellipsoid.fp3Center)).Point (), fd3Inverse * fv3Direction };
         FSPHERE4   fs4Unit    = { { 0.0f, 0.0f, 0.0f }, 1.0f };

         bResult = fr6Unit.Intersect (fs4Unit, fT);
      }

      return bResult;
   }

   bool FRAY6::Intersect (const FBOX6& fb6Box, float& fT) const
   {
      bool  bResult = false;
      float fT_Near = -std::numeric_limits<float>::infinity ();
      float fT_Far  = std::numeric_limits<float>::infinity ();

      if (Slab (fp3Origin.fX, fv3Direction.fX, fb6Box.fp3Minimum.fX, fb6Box.fp3Maximum.fX, fT_Near, fT_Far)
      &&  Slab (fp3Origin.fY, fv3Direction.fY, fb6Box.fp3Minimum.fY, fb6Box.fp3Maximum.fY, fT_Near, fT_Far)
      &&  Slab (fp3Origin.fZ, fv3Direction.fZ, fb6Box.fp3Minimum.fZ, fb6Box.fp3Maximum.fZ, fT_Near, fT_Far)
      &&  fT_Near <= fT_Far  &&  fT_Far >= 0.0f)
      {
         fT = fT_Near >= 0.0f ? fT_Near : fT_Far;
         bResult = true;
      }

      return bResult;
   }

   FRAY6 FRAY6::Transform (const FMATRIX44& fm44Transform) const
   {
      FRAY6 fr6Result = { fm44Transform * fp3Origin, fm44Transform * fv3Direction };

      return fr6Result;
   }

   /****************************************************************************************************************************
   **                                                         FPLANE4                                                         **
   ****************************************************************************************************************************/

   float FPLANE4::Distance (const FPOINT3& fp3Location) const
   {
      return fv3Normal.Dot (fp3Location.Vector ()) - fDistance;
   }

   // The nearest point on the plane; the point itself when the normal is zero.
   FPOINT3 FPLANE4::Project (const FPOINT3& fp3Location) const
   {
      FPOINT3 fp3Result       = fp3Location;
      float   fLength_Squared = fv3Normal.Length_Squared ();

      if (fLength_Squared > 0.0f)
         fp3Result = fp3Location - fv3Normal * (Distance (fp3Location) / fLength_Squared);

      return fp3Result;
   }

   FPLANE4 FPLANE4::Unit () const
   {
      FPLANE4 fl4Result = *this;
      float   fLength   = fv3Normal.Length ();

      if (fLength > 0.0f)
         fl4Result = { fv3Normal / fLength, fDistance / fLength };

      return fl4Result;
   }

   // A normal does not move like a direction under a non-uniform scale: it
   // takes the inverse transpose. The result has a unit normal.
   FPLANE4 FPLANE4::Transform (const FMATRIX44& fm44Transform) const
   {
      FPLANE4 fl4Result       = *this;
      float   fLength_Squared = fv3Normal.Length_Squared ();

      if (fLength_Squared > 0.0f)
      {
         FPOINT3  fp3On         = (fv3Normal * (fDistance / fLength_Squared)).Point ();
         FVECTOR3 fv3Normal_New = fm44Transform.Cartesian ().Inverse ().Transpose () * fv3Normal;

         fl4Result = Point_Normal (fm44Transform * fp3On, fv3Normal_New);
      }

      return fl4Result;
   }

   FPLANE4 FPLANE4::Point_Normal (const FPOINT3& fp3Location, const FVECTOR3& fv3Normal)
   {
      FVECTOR3 fv3Unit   = fv3Normal.Unit ();
      FPLANE4  fl4Result = { fv3Unit, fv3Unit.Dot (fp3Location.Vector ()) };

      return fl4Result;
   }

   // Counterclockwise A, B, C (seen from the front) face the normal toward the
   // viewer.
   FPLANE4 FPLANE4::Points (const FPOINT3& fp3A, const FPOINT3& fp3B, const FPOINT3& fp3C)
   {
      return Point_Normal (fp3A, (fp3B - fp3A).Cross (fp3C - fp3A));
   }
}
