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

#ifndef ECLIPS3_GEOMETRY_H
#define ECLIPS3_GEOMETRY_H

// Geometry primitives in double and float. A type name says its precision
// (D or F), its kind and how many components it stores; a variable's
// prefix says the same (dp3 for a DPOINT3, fm44 for an FMATRIX44). Every
// type is plain data, layout-compatible with an array of its components.
//
// The world is right-handed and Z-up. Angles are radians. Matrices are
// column-major (element [column * N + row]) and act on column vectors, so
// a 4x4 holds its translation in elements 12 to 14.

namespace ECLIPS3
{
   constexpr double PI      = 3.14159265358979323846;
   constexpr double TWO_PI  = 2.0 * PI;
   constexpr double HALF_PI = 0.5 * PI;

   struct DOUBLE2;
   struct DOUBLE3;
   struct DOUBLE4;
   struct DPOINT2;
   struct DPOINT3;
   struct DPOINT4;
   struct DVECTOR2;
   struct DVECTOR3;
   struct DVECTOR4;
   struct DDIAGONAL2;
   struct DDIAGONAL3;
   struct DDIAGONAL4;
   struct DQUAT4;
   struct DMATRIX33;
   struct DMATRIX44;
   struct DCYLINDRICAL3;
   struct DGEOGRAPHIC3;
   struct DSPHERE4;
   struct DELLIPSOID6;
   struct DBOX6;
   struct DRAY6;
   struct DPLANE4;

   struct FLOAT2;
   struct FLOAT3;
   struct FLOAT4;
   struct FPOINT2;
   struct FPOINT3;
   struct FPOINT4;
   struct FVECTOR2;
   struct FVECTOR3;
   struct FVECTOR4;
   struct FDIAGONAL2;
   struct FDIAGONAL3;
   struct FDIAGONAL4;
   struct FQUAT4;
   struct FMATRIX33;
   struct FMATRIX44;
   struct FCYLINDRICAL3;
   struct FGEOGRAPHIC3;
   struct FSPHERE4;
   struct FELLIPSOID6;
   struct FBOX6;
   struct FRAY6;
   struct FPLANE4;

   /****************************************************************************************************************************
   **                                                     Double precision                                                    **
   ****************************************************************************************************************************/

   // Angles are radians throughout. Angle_Wrap brings an angle into (-PI, PI].

   double Radians    (double dDegrees);
   double Degrees    (double dRadians);
   double Angle_Wrap (double dAngle);

   // Plain storage: numbers with no geometric meaning, so no operations.

   struct DOUBLE2
   {
      double dX;
      double dY;

      FLOAT2 Float () const;
   };

   struct DOUBLE3
   {
      double dX;
      double dY;
      double dZ;

      FLOAT3 Float () const;
   };

   struct DOUBLE4
   {
      double dX;
      double dY;
      double dZ;
      double dW;

      FLOAT4 Float () const;
   };

   // A location. Two points subtract to a vector, and a vector moves a point;
   // points never add. The count is storage, not dimension: a POINT3 is a 3D
   // point, or a 2D point in homogeneous form (z = 1) for matrix work, and a
   // POINT4 is a 3D point in homogeneous form (w = 1).

   struct DPOINT2
   {
      double   dX;
      double   dY;

      DVECTOR2 operator-        (const DPOINT2& dp2Other) const;
      DPOINT2  operator+        (const DVECTOR2& dv2Offset) const;
      DPOINT2  operator-        (const DVECTOR2& dv2Offset) const;
      DPOINT2& operator+=       (const DVECTOR2& dv2Offset);
      DPOINT2& operator-=       (const DVECTOR2& dv2Offset);

      double   Distance         (const DPOINT2& dp2Other) const;
      double   Distance_Squared (const DPOINT2& dp2Other) const;
      DPOINT2  Interpolate      (const DPOINT2& dp2Target, double dT) const;
      DVECTOR2 Vector           () const;
      DPOINT3  Homogeneous      () const;
      FPOINT2  Float            () const;
   };

   struct DPOINT3
   {
      double        dX;
      double        dY;
      double        dZ;

      DVECTOR3      operator-        (const DPOINT3& dp3Other) const;
      DPOINT3       operator+        (const DVECTOR3& dv3Offset) const;
      DPOINT3       operator-        (const DVECTOR3& dv3Offset) const;
      DPOINT3&      operator+=       (const DVECTOR3& dv3Offset);
      DPOINT3&      operator-=       (const DVECTOR3& dv3Offset);

      double        Distance         (const DPOINT3& dp3Other) const;
      double        Distance_Squared (const DPOINT3& dp3Other) const;
      DPOINT3       Interpolate      (const DPOINT3& dp3Target, double dT) const;
      DVECTOR3      Vector           () const;
      DPOINT4       Homogeneous      () const;
      DPOINT2       Cartesian        () const;
      DCYLINDRICAL3 Cylindrical      () const;
      DGEOGRAPHIC3  Geographic       () const;
      FPOINT3       Float            () const;
   };

   struct DPOINT4
   {
      double   dX;
      double   dY;
      double   dZ;
      double   dW;

      DVECTOR4 operator-        (const DPOINT4& dp4Other) const;
      DPOINT4  operator+        (const DVECTOR4& dv4Offset) const;
      DPOINT4  operator-        (const DVECTOR4& dv4Offset) const;
      DPOINT4& operator+=       (const DVECTOR4& dv4Offset);
      DPOINT4& operator-=       (const DVECTOR4& dv4Offset);

      double   Distance         (const DPOINT4& dp4Other) const;
      double   Distance_Squared (const DPOINT4& dp4Other) const;
      DPOINT4  Interpolate      (const DPOINT4& dp4Target, double dT) const;
      DVECTOR4 Vector           () const;
      DPOINT3  Cartesian        () const;
      FPOINT4  Float            () const;
   };

   // A direction or a difference: rotates and scales, never translates. A
   // VECTOR3 is a 3D vector, or a 2D vector in homogeneous form (z = 0); a
   // VECTOR4 is a 3D vector in homogeneous form (w = 0).

   struct DVECTOR2
   {
      double    dX;
      double    dY;

      DVECTOR2  operator+      (const DVECTOR2& dv2Other) const;
      DVECTOR2  operator-      (const DVECTOR2& dv2Other) const;
      DVECTOR2  operator-      () const;
      DVECTOR2  operator*      (double dScale) const;
      DVECTOR2  operator/      (double dScale) const;
      DVECTOR2& operator+=     (const DVECTOR2& dv2Other);
      DVECTOR2& operator-=     (const DVECTOR2& dv2Other);
      DVECTOR2& operator*=     (double dScale);
      DVECTOR2& operator/=     (double dScale);

      double    Dot            (const DVECTOR2& dv2Other) const;
      double    Cross          (const DVECTOR2& dv2Other) const;
      double    Length         () const;
      double    Length_Squared () const;
      DVECTOR2  Unit           () const;
      double    Angle          (const DVECTOR2& dv2Other) const;
      DVECTOR2  Perpendicular  () const;
      DVECTOR2  Project        (const DVECTOR2& dv2Onto) const;
      DVECTOR2  Reject         (const DVECTOR2& dv2From) const;
      DVECTOR2  Reflect        (const DVECTOR2& dv2Normal) const;
      DVECTOR2  Interpolate    (const DVECTOR2& dv2Target, double dT) const;
      DPOINT2   Point          () const;
      DVECTOR3  Homogeneous    () const;
      FVECTOR2  Float          () const;
   };

   struct DVECTOR3
   {
      double    dX;
      double    dY;
      double    dZ;

      DVECTOR3  operator+      (const DVECTOR3& dv3Other) const;
      DVECTOR3  operator-      (const DVECTOR3& dv3Other) const;
      DVECTOR3  operator-      () const;
      DVECTOR3  operator*      (double dScale) const;
      DVECTOR3  operator/      (double dScale) const;
      DVECTOR3& operator+=     (const DVECTOR3& dv3Other);
      DVECTOR3& operator-=     (const DVECTOR3& dv3Other);
      DVECTOR3& operator*=     (double dScale);
      DVECTOR3& operator/=     (double dScale);

      double    Dot            (const DVECTOR3& dv3Other) const;
      DVECTOR3  Cross          (const DVECTOR3& dv3Other) const;
      double    Length         () const;
      double    Length_Squared () const;
      DVECTOR3  Unit           () const;
      double    Angle          (const DVECTOR3& dv3Other) const;
      DVECTOR3  Perpendicular  () const;
      DVECTOR3  Project        (const DVECTOR3& dv3Onto) const;
      DVECTOR3  Reject         (const DVECTOR3& dv3From) const;
      DVECTOR3  Reflect        (const DVECTOR3& dv3Normal) const;
      DVECTOR3  Interpolate    (const DVECTOR3& dv3Target, double dT) const;
      DPOINT3   Point          () const;
      DVECTOR4  Homogeneous    () const;
      DVECTOR2  Cartesian      () const;
      FVECTOR3  Float          () const;
   };

   struct DVECTOR4
   {
      double    dX;
      double    dY;
      double    dZ;
      double    dW;

      DVECTOR4  operator+      (const DVECTOR4& dv4Other) const;
      DVECTOR4  operator-      (const DVECTOR4& dv4Other) const;
      DVECTOR4  operator-      () const;
      DVECTOR4  operator*      (double dScale) const;
      DVECTOR4  operator/      (double dScale) const;
      DVECTOR4& operator+=     (const DVECTOR4& dv4Other);
      DVECTOR4& operator-=     (const DVECTOR4& dv4Other);
      DVECTOR4& operator*=     (double dScale);
      DVECTOR4& operator/=     (double dScale);

      double    Dot            (const DVECTOR4& dv4Other) const;
      double    Length         () const;
      double    Length_Squared () const;
      DVECTOR4  Unit           () const;
      DVECTOR4  Interpolate    (const DVECTOR4& dv4Target, double dT) const;
      DPOINT4   Point          () const;
      DVECTOR3  Cartesian      () const;
      FVECTOR4  Float          () const;
   };

   // Per-axis factors or sizes (a scale, a bound's half-widths): the diagonal of
   // a matrix, applied axis by axis. Its identity is all ones, not zero.

   struct DDIAGONAL2
   {
      double            dX;
      double            dY;

      DDIAGONAL2        operator*   (const DDIAGONAL2& dd2Other) const;
      DVECTOR2          operator*   (const DVECTOR2& dv2Direction) const;
      DPOINT2           operator*   (const DPOINT2& dp2Location) const;
      DDIAGONAL2&       operator*=  (const DDIAGONAL2& dd2Other);

      DDIAGONAL2        Inverse     () const;
      double            Determinant () const;
      double            Maximum     () const;
      double            Minimum     () const;
      DDIAGONAL3        Homogeneous () const;
      FDIAGONAL2        Float       () const;

      static DDIAGONAL2 Identity    ();
   };

   struct DDIAGONAL3
   {
      double            dX;
      double            dY;
      double            dZ;

      DDIAGONAL3        operator*   (const DDIAGONAL3& dd3Other) const;
      DVECTOR3          operator*   (const DVECTOR3& dv3Direction) const;
      DPOINT3           operator*   (const DPOINT3& dp3Location) const;
      DDIAGONAL3&       operator*=  (const DDIAGONAL3& dd3Other);

      DDIAGONAL3        Inverse     () const;
      double            Determinant () const;
      double            Maximum     () const;
      double            Minimum     () const;
      DDIAGONAL4        Homogeneous () const;
      DDIAGONAL2        Cartesian   () const;
      FDIAGONAL3        Float       () const;

      static DDIAGONAL3 Identity    ();
   };

   struct DDIAGONAL4
   {
      double            dX;
      double            dY;
      double            dZ;
      double            dW;

      DDIAGONAL4        operator*   (const DDIAGONAL4& dd4Other) const;
      DVECTOR4          operator*   (const DVECTOR4& dv4Direction) const;
      DPOINT4           operator*   (const DPOINT4& dp4Location) const;
      DDIAGONAL4&       operator*=  (const DDIAGONAL4& dd4Other);

      DDIAGONAL4        Inverse     () const;
      double            Determinant () const;
      double            Maximum     () const;
      double            Minimum     () const;
      DDIAGONAL3        Cartesian   () const;
      FDIAGONAL4        Float       () const;

      static DDIAGONAL4 Identity    ();
   };

   // A rotation (x, y, z the imaginary part, w the real part). The product
   // q1 * q2 applies q2 first, then q1. Rotate and Interpolate expect a unit
   // quaternion. Basis is the rotation that turns +X onto dv3AxisX and tips +Z
   // as close to dv3AxisZ as it can go.

   struct DQUAT4
   {
      double        dX;
      double        dY;
      double        dZ;
      double        dW;

      DQUAT4        operator*      (const DQUAT4& dq4Other) const;
      DQUAT4&       operator*=     (const DQUAT4& dq4Other);

      double        Dot            (const DQUAT4& dq4Other) const;
      double        Length         () const;
      double        Length_Squared () const;
      DQUAT4        Unit           () const;
      DQUAT4        Conjugate      () const;
      DQUAT4        Inverse        () const;
      DVECTOR3      Axis           () const;
      double        Angle          () const;
      DVECTOR3      Rotate         (const DVECTOR3& dv3Direction) const;
      DPOINT3       Rotate         (const DPOINT3& dp3Location) const;
      DQUAT4        Interpolate    (const DQUAT4& dq4Target, double dT) const;
      DMATRIX33     Matrix         () const;
      FQUAT4        Float          () const;

      static DQUAT4 Identity       ();
      static DQUAT4 Axis_Angle     (const DVECTOR3& dv3Axis, double dAngle);
      static DQUAT4 Arc            (const DVECTOR3& dv3From, const DVECTOR3& dv3To);
      static DQUAT4 Basis          (const DVECTOR3& dv3AxisX, const DVECTOR3& dv3AxisZ);
   };

   // A linear transform, column-major: the element at (row, column) is
   // adElement[column * 3 + row], and column n is where axis n goes. Applied to
   // a point it turns and scales about the origin. A singular matrix inverts to
   // all zeros. Decompose assumes no shear; a mirror shows as a negative x scale.

   struct DMATRIX33
   {
      double           adElement[9];

      DMATRIX33        operator*   (const DMATRIX33& dm33Other) const;
      DVECTOR3         operator*   (const DVECTOR3& dv3Direction) const;
      DPOINT3          operator*   (const DPOINT3& dp3Location) const;
      DMATRIX33&       operator*=  (const DMATRIX33& dm33Other);

      double           Element     (int nRow, int nColumn) const;
      void             Element     (int nRow, int nColumn, double dValue);
      DVECTOR3         Column      (int nColumn) const;
      void             Column      (int nColumn, const DVECTOR3& dv3Column);
      DVECTOR3         Row         (int nRow) const;
      DMATRIX33        Transpose   () const;
      DMATRIX33        Inverse     () const;
      double           Determinant () const;
      double           Trace       () const;
      void             Decompose   (DQUAT4& dq4Rotation, DDIAGONAL3& dd3Scale) const;
      DMATRIX44        Homogeneous () const;
      FMATRIX33        Float       () const;

      static DMATRIX33 Identity    ();
      static DMATRIX33 Rotation    (const DQUAT4& dq4Rotation);
      static DMATRIX33 Scale       (const DDIAGONAL3& dd3Scale);
      static DMATRIX33 Compose     (const DQUAT4& dq4Rotation, const DDIAGONAL3& dd3Scale);
      static DMATRIX33 Basis       (const DVECTOR3& dv3AxisX, const DVECTOR3& dv3AxisY, const DVECTOR3& dv3AxisZ);
   };

   // An affine or projective transform, column-major like DMATRIX33, with the
   // translation in adElement[12..14]. Compose applies scale, then rotation,
   // then translation, and Decompose undoes it. A point carries w = 1 and takes
   // the translation; a vector carries w = 0 and does not.

   struct DMATRIX44
   {
      double           adElement[16];

      DMATRIX44        operator*   (const DMATRIX44& dm44Other) const;
      DPOINT3          operator*   (const DPOINT3& dp3Location) const;
      DVECTOR3         operator*   (const DVECTOR3& dv3Direction) const;
      DPOINT4          operator*   (const DPOINT4& dp4Location) const;
      DVECTOR4         operator*   (const DVECTOR4& dv4Direction) const;
      DMATRIX44&       operator*=  (const DMATRIX44& dm44Other);

      double           Element     (int nRow, int nColumn) const;
      void             Element     (int nRow, int nColumn, double dValue);
      DVECTOR4         Column      (int nColumn) const;
      void             Column      (int nColumn, const DVECTOR4& dv4Column);
      DVECTOR4         Row         (int nRow) const;
      DMATRIX44        Transpose   () const;
      DMATRIX44        Inverse     () const;
      double           Determinant () const;
      void             Decompose   (DPOINT3& dp3Position, DQUAT4& dq4Rotation, DDIAGONAL3& dd3Scale) const;
      DMATRIX33        Cartesian   () const;
      FMATRIX44        Float       () const;

      static DMATRIX44 Identity    ();
      static DMATRIX44 Translation (const DVECTOR3& dv3Offset);
      static DMATRIX44 Rotation    (const DQUAT4& dq4Rotation);
      static DMATRIX44 Scale       (const DDIAGONAL3& dd3Scale);
      static DMATRIX44 Compose     (const DPOINT3& dp3Position, const DQUAT4& dq4Rotation, const DDIAGONAL3& dd3Scale);
   };

   // A place on a cylinder about the +Z axis: the azimuth turns from +X toward
   // +Y, the height runs along +Z. Its frame is the surface's own: x along the
   // azimuth, y along +Z, z out from the axis. It is the geographic frame at
   // latitude 0. A negative radius puts the place on the inside, facing the
   // axis: the same point, with x and z reversed.

   struct DCYLINDRICAL3
   {
      double        dAzimuth;
      double        dHeight;
      double        dRadius;

      DPOINT3       Point    () const;
      DQUAT4        Rotation () const;
      DMATRIX44     Frame    () const;
      FCYLINDRICAL3 Float    () const;
   };

   // A place on a sphere about the origin, +Z the north pole: the longitude
   // turns from +X toward +Y, the latitude rises toward +Z. Its frame is east,
   // north, up (x, y, z). A negative radius puts the place on the inside,
   // facing the centre: the same point, with x and z reversed.

   struct DGEOGRAPHIC3
   {
      double       dLatitude;
      double       dLongitude;
      double       dRadius;

      DPOINT3      Point    () const;
      DQUAT4       Rotation () const;
      DMATRIX44    Frame    () const;
      FGEOGRAPHIC3 Float    () const;
   };

   // A ball. A negative radius is empty: it contains nothing, and extending it
   // by a point or a sphere gives that point or sphere.

   struct DSPHERE4
   {
      DPOINT3         dp3Center;
      double          dRadius;

      bool            IsEmpty    () const;
      bool            Contains   (const DPOINT3& dp3Location) const;
      bool            Intersects (const DSPHERE4& ds4Other) const;
      DSPHERE4        Extend     (const DPOINT3& dp3Location) const;
      DSPHERE4        Extend     (const DSPHERE4& ds4Other) const;
      DSPHERE4        Transform  (const DMATRIX44& dm44Transform) const;
      DBOX6           Box        () const;
      DELLIPSOID6     Ellipsoid  () const;
      FSPHERE4        Float      () const;

      static DSPHERE4 Empty      ();
   };

   // A body's shape: a centre and its three radii, along the x, y and z axes
   // of the frame it is given in (for a body, the body's own frame). Radius
   // and Surface measure along a direction from the centre. Scale is how far
   // the ellipsoid would have to grow or shrink to pass through a point:
   // under 1 inside, 1 on the surface, over 1 outside. Normal is the outward
   // normal of the ellipsoid of that scale through the point. Distance_Radial
   // is the distance to the surface along the line through the centre,
   // negative inside: exact on a sphere and never less than the shortest
   // distance, so close for a near-round body (Earth: a few parts per million
   // near the surface) and poor for a long one. A negative radius is empty.

   struct DELLIPSOID6
   {
      DPOINT3            dp3Center;
      DDIAGONAL3         dd3Radius;

      bool               IsEmpty         () const;
      bool               Contains        (const DPOINT3& dp3Location) const;
      double             Scale           (const DPOINT3& dp3Location) const;
      double             Radius          (const DVECTOR3& dv3Direction) const;
      DPOINT3            Surface         (const DVECTOR3& dv3Direction) const;
      DVECTOR3           Normal          (const DPOINT3& dp3Location) const;
      double             Distance_Radial (const DPOINT3& dp3Location) const;
      double             Volume          () const;
      DBOX6              Box             () const;
      DSPHERE4           Sphere          () const;
      FELLIPSOID6        Float           () const;

      static DELLIPSOID6 Empty           ();
   };

   // An axis-aligned box from its least to its greatest corner. Empty has the
   // least corner above the greatest, so it contains nothing, and extending it
   // by a point or a box gives that point or box.

   struct DBOX6
   {
      DPOINT3      dp3Minimum;
      DPOINT3      dp3Maximum;

      bool         IsEmpty    () const;
      bool         Contains   (const DPOINT3& dp3Location) const;
      bool         Intersects (const DBOX6& db6Other) const;
      DBOX6        Extend     (const DPOINT3& dp3Location) const;
      DBOX6        Extend     (const DBOX6& db6Other) const;
      DBOX6        Transform  (const DMATRIX44& dm44Transform) const;
      DPOINT3      Center     () const;
      DDIAGONAL3   Half       () const;
      DDIAGONAL3   Size       () const;
      DSPHERE4     Sphere     () const;
      FBOX6        Float      () const;

      static DBOX6 Empty      ();
      static DBOX6 Centered   (const DPOINT3& dp3Center, const DDIAGONAL3& dd3Half);
   };

   // A half-line from its origin along its direction; the point at dT is
   // origin + direction * dT. The direction need not be unit length, and dT is
   // measured in its lengths. Intersect gives the nearest hit at dT >= 0 (the
   // exit, when the origin is inside).

   struct DRAY6
   {
      DPOINT3  dp3Origin;
      DVECTOR3 dv3Direction;

      DPOINT3  Point     (double dT) const;
      double   Closest   (const DPOINT3& dp3Location) const;
      double   Distance  (const DPOINT3& dp3Location) const;
      bool     Intersect (const DPLANE4& dl4Plane, double& dT) const;
      bool     Intersect (const DSPHERE4& ds4Sphere, double& dT) const;
      bool     Intersect (const DELLIPSOID6& de6Ellipsoid, double& dT) const;
      bool     Intersect (const DBOX6& db6Box, double& dT) const;
      DRAY6    Transform (const DMATRIX44& dm44Transform) const;
      FRAY6    Float     () const;
   };

   // The points where normal . point = distance. With a unit normal, Distance
   // is the signed distance from the plane, positive on the normal's side.

   struct DPLANE4
   {
      DVECTOR3       dv3Normal;
      double         dDistance;

      double         Distance     (const DPOINT3& dp3Location) const;
      DPOINT3        Project      (const DPOINT3& dp3Location) const;
      DPLANE4        Unit         () const;
      DPLANE4        Transform    (const DMATRIX44& dm44Transform) const;
      FPLANE4        Float        () const;

      static DPLANE4 Point_Normal (const DPOINT3& dp3Location, const DVECTOR3& dv3Normal);
      static DPLANE4 Points       (const DPOINT3& dp3A, const DPOINT3& dp3B, const DPOINT3& dp3C);
   };

   /****************************************************************************************************************************
   **                                                     Float precision                                                     **
   ****************************************************************************************************************************/

   // The same types and operations as above, in float.

   float Radians    (float fDegrees);
   float Degrees    (float fRadians);
   float Angle_Wrap (float fAngle);

   struct FLOAT2
   {
      float   fX;
      float   fY;

      DOUBLE2 Double () const;
   };

   struct FLOAT3
   {
      float   fX;
      float   fY;
      float   fZ;

      DOUBLE3 Double () const;
   };

   struct FLOAT4
   {
      float   fX;
      float   fY;
      float   fZ;
      float   fW;

      DOUBLE4 Double () const;
   };

   struct FPOINT2
   {
      float    fX;
      float    fY;

      FVECTOR2 operator-        (const FPOINT2& fp2Other) const;
      FPOINT2  operator+        (const FVECTOR2& fv2Offset) const;
      FPOINT2  operator-        (const FVECTOR2& fv2Offset) const;
      FPOINT2& operator+=       (const FVECTOR2& fv2Offset);
      FPOINT2& operator-=       (const FVECTOR2& fv2Offset);

      float    Distance         (const FPOINT2& fp2Other) const;
      float    Distance_Squared (const FPOINT2& fp2Other) const;
      FPOINT2  Interpolate      (const FPOINT2& fp2Target, float fT) const;
      FVECTOR2 Vector           () const;
      FPOINT3  Homogeneous      () const;
      DPOINT2  Double           () const;
   };

   struct FPOINT3
   {
      float         fX;
      float         fY;
      float         fZ;

      FVECTOR3      operator-        (const FPOINT3& fp3Other) const;
      FPOINT3       operator+        (const FVECTOR3& fv3Offset) const;
      FPOINT3       operator-        (const FVECTOR3& fv3Offset) const;
      FPOINT3&      operator+=       (const FVECTOR3& fv3Offset);
      FPOINT3&      operator-=       (const FVECTOR3& fv3Offset);

      float         Distance         (const FPOINT3& fp3Other) const;
      float         Distance_Squared (const FPOINT3& fp3Other) const;
      FPOINT3       Interpolate      (const FPOINT3& fp3Target, float fT) const;
      FVECTOR3      Vector           () const;
      FPOINT4       Homogeneous      () const;
      FPOINT2       Cartesian        () const;
      FCYLINDRICAL3 Cylindrical      () const;
      FGEOGRAPHIC3  Geographic       () const;
      DPOINT3       Double           () const;
   };

   struct FPOINT4
   {
      float    fX;
      float    fY;
      float    fZ;
      float    fW;

      FVECTOR4 operator-        (const FPOINT4& fp4Other) const;
      FPOINT4  operator+        (const FVECTOR4& fv4Offset) const;
      FPOINT4  operator-        (const FVECTOR4& fv4Offset) const;
      FPOINT4& operator+=       (const FVECTOR4& fv4Offset);
      FPOINT4& operator-=       (const FVECTOR4& fv4Offset);

      float    Distance         (const FPOINT4& fp4Other) const;
      float    Distance_Squared (const FPOINT4& fp4Other) const;
      FPOINT4  Interpolate      (const FPOINT4& fp4Target, float fT) const;
      FVECTOR4 Vector           () const;
      FPOINT3  Cartesian        () const;
      DPOINT4  Double           () const;
   };

   struct FVECTOR2
   {
      float     fX;
      float     fY;

      FVECTOR2  operator+      (const FVECTOR2& fv2Other) const;
      FVECTOR2  operator-      (const FVECTOR2& fv2Other) const;
      FVECTOR2  operator-      () const;
      FVECTOR2  operator*      (float fScale) const;
      FVECTOR2  operator/      (float fScale) const;
      FVECTOR2& operator+=     (const FVECTOR2& fv2Other);
      FVECTOR2& operator-=     (const FVECTOR2& fv2Other);
      FVECTOR2& operator*=     (float fScale);
      FVECTOR2& operator/=     (float fScale);

      float     Dot            (const FVECTOR2& fv2Other) const;
      float     Cross          (const FVECTOR2& fv2Other) const;
      float     Length         () const;
      float     Length_Squared () const;
      FVECTOR2  Unit           () const;
      float     Angle          (const FVECTOR2& fv2Other) const;
      FVECTOR2  Perpendicular  () const;
      FVECTOR2  Project        (const FVECTOR2& fv2Onto) const;
      FVECTOR2  Reject         (const FVECTOR2& fv2From) const;
      FVECTOR2  Reflect        (const FVECTOR2& fv2Normal) const;
      FVECTOR2  Interpolate    (const FVECTOR2& fv2Target, float fT) const;
      FPOINT2   Point          () const;
      FVECTOR3  Homogeneous    () const;
      DVECTOR2  Double         () const;
   };

   struct FVECTOR3
   {
      float     fX;
      float     fY;
      float     fZ;

      FVECTOR3  operator+      (const FVECTOR3& fv3Other) const;
      FVECTOR3  operator-      (const FVECTOR3& fv3Other) const;
      FVECTOR3  operator-      () const;
      FVECTOR3  operator*      (float fScale) const;
      FVECTOR3  operator/      (float fScale) const;
      FVECTOR3& operator+=     (const FVECTOR3& fv3Other);
      FVECTOR3& operator-=     (const FVECTOR3& fv3Other);
      FVECTOR3& operator*=     (float fScale);
      FVECTOR3& operator/=     (float fScale);

      float     Dot            (const FVECTOR3& fv3Other) const;
      FVECTOR3  Cross          (const FVECTOR3& fv3Other) const;
      float     Length         () const;
      float     Length_Squared () const;
      FVECTOR3  Unit           () const;
      float     Angle          (const FVECTOR3& fv3Other) const;
      FVECTOR3  Perpendicular  () const;
      FVECTOR3  Project        (const FVECTOR3& fv3Onto) const;
      FVECTOR3  Reject         (const FVECTOR3& fv3From) const;
      FVECTOR3  Reflect        (const FVECTOR3& fv3Normal) const;
      FVECTOR3  Interpolate    (const FVECTOR3& fv3Target, float fT) const;
      FPOINT3   Point          () const;
      FVECTOR4  Homogeneous    () const;
      FVECTOR2  Cartesian      () const;
      DVECTOR3  Double         () const;
   };

   struct FVECTOR4
   {
      float     fX;
      float     fY;
      float     fZ;
      float     fW;

      FVECTOR4  operator+      (const FVECTOR4& fv4Other) const;
      FVECTOR4  operator-      (const FVECTOR4& fv4Other) const;
      FVECTOR4  operator-      () const;
      FVECTOR4  operator*      (float fScale) const;
      FVECTOR4  operator/      (float fScale) const;
      FVECTOR4& operator+=     (const FVECTOR4& fv4Other);
      FVECTOR4& operator-=     (const FVECTOR4& fv4Other);
      FVECTOR4& operator*=     (float fScale);
      FVECTOR4& operator/=     (float fScale);

      float     Dot            (const FVECTOR4& fv4Other) const;
      float     Length         () const;
      float     Length_Squared () const;
      FVECTOR4  Unit           () const;
      FVECTOR4  Interpolate    (const FVECTOR4& fv4Target, float fT) const;
      FPOINT4   Point          () const;
      FVECTOR3  Cartesian      () const;
      DVECTOR4  Double         () const;
   };

   struct FDIAGONAL2
   {
      float             fX;
      float             fY;

      FDIAGONAL2        operator*   (const FDIAGONAL2& fd2Other) const;
      FVECTOR2          operator*   (const FVECTOR2& fv2Direction) const;
      FPOINT2           operator*   (const FPOINT2& fp2Location) const;
      FDIAGONAL2&       operator*=  (const FDIAGONAL2& fd2Other);

      FDIAGONAL2        Inverse     () const;
      float             Determinant () const;
      float             Maximum     () const;
      float             Minimum     () const;
      FDIAGONAL3        Homogeneous () const;
      DDIAGONAL2        Double      () const;

      static FDIAGONAL2 Identity    ();
   };

   struct FDIAGONAL3
   {
      float             fX;
      float             fY;
      float             fZ;

      FDIAGONAL3        operator*   (const FDIAGONAL3& fd3Other) const;
      FVECTOR3          operator*   (const FVECTOR3& fv3Direction) const;
      FPOINT3           operator*   (const FPOINT3& fp3Location) const;
      FDIAGONAL3&       operator*=  (const FDIAGONAL3& fd3Other);

      FDIAGONAL3        Inverse     () const;
      float             Determinant () const;
      float             Maximum     () const;
      float             Minimum     () const;
      FDIAGONAL4        Homogeneous () const;
      FDIAGONAL2        Cartesian   () const;
      DDIAGONAL3        Double      () const;

      static FDIAGONAL3 Identity    ();
   };

   struct FDIAGONAL4
   {
      float             fX;
      float             fY;
      float             fZ;
      float             fW;

      FDIAGONAL4        operator*   (const FDIAGONAL4& fd4Other) const;
      FVECTOR4          operator*   (const FVECTOR4& fv4Direction) const;
      FPOINT4           operator*   (const FPOINT4& fp4Location) const;
      FDIAGONAL4&       operator*=  (const FDIAGONAL4& fd4Other);

      FDIAGONAL4        Inverse     () const;
      float             Determinant () const;
      float             Maximum     () const;
      float             Minimum     () const;
      FDIAGONAL3        Cartesian   () const;
      DDIAGONAL4        Double      () const;

      static FDIAGONAL4 Identity    ();
   };

   struct FQUAT4
   {
      float         fX;
      float         fY;
      float         fZ;
      float         fW;

      FQUAT4        operator*      (const FQUAT4& fq4Other) const;
      FQUAT4&       operator*=     (const FQUAT4& fq4Other);

      float         Dot            (const FQUAT4& fq4Other) const;
      float         Length         () const;
      float         Length_Squared () const;
      FQUAT4        Unit           () const;
      FQUAT4        Conjugate      () const;
      FQUAT4        Inverse        () const;
      FVECTOR3      Axis           () const;
      float         Angle          () const;
      FVECTOR3      Rotate         (const FVECTOR3& fv3Direction) const;
      FPOINT3       Rotate         (const FPOINT3& fp3Location) const;
      FQUAT4        Interpolate    (const FQUAT4& fq4Target, float fT) const;
      FMATRIX33     Matrix         () const;
      DQUAT4        Double         () const;

      static FQUAT4 Identity       ();
      static FQUAT4 Axis_Angle     (const FVECTOR3& fv3Axis, float fAngle);
      static FQUAT4 Arc            (const FVECTOR3& fv3From, const FVECTOR3& fv3To);
      static FQUAT4 Basis          (const FVECTOR3& fv3AxisX, const FVECTOR3& fv3AxisZ);
   };

   struct FMATRIX33
   {
      float            afElement[9];

      FMATRIX33        operator*   (const FMATRIX33& fm33Other) const;
      FVECTOR3         operator*   (const FVECTOR3& fv3Direction) const;
      FPOINT3          operator*   (const FPOINT3& fp3Location) const;
      FMATRIX33&       operator*=  (const FMATRIX33& fm33Other);

      float            Element     (int nRow, int nColumn) const;
      void             Element     (int nRow, int nColumn, float fValue);
      FVECTOR3         Column      (int nColumn) const;
      void             Column      (int nColumn, const FVECTOR3& fv3Column);
      FVECTOR3         Row         (int nRow) const;
      FMATRIX33        Transpose   () const;
      FMATRIX33        Inverse     () const;
      float            Determinant () const;
      float            Trace       () const;
      void             Decompose   (FQUAT4& fq4Rotation, FDIAGONAL3& fd3Scale) const;
      FMATRIX44        Homogeneous () const;
      DMATRIX33        Double      () const;

      static FMATRIX33 Identity    ();
      static FMATRIX33 Rotation    (const FQUAT4& fq4Rotation);
      static FMATRIX33 Scale       (const FDIAGONAL3& fd3Scale);
      static FMATRIX33 Compose     (const FQUAT4& fq4Rotation, const FDIAGONAL3& fd3Scale);
      static FMATRIX33 Basis       (const FVECTOR3& fv3AxisX, const FVECTOR3& fv3AxisY, const FVECTOR3& fv3AxisZ);
   };

   struct FMATRIX44
   {
      float            afElement[16];

      FMATRIX44        operator*   (const FMATRIX44& fm44Other) const;
      FPOINT3          operator*   (const FPOINT3& fp3Location) const;
      FVECTOR3         operator*   (const FVECTOR3& fv3Direction) const;
      FPOINT4          operator*   (const FPOINT4& fp4Location) const;
      FVECTOR4         operator*   (const FVECTOR4& fv4Direction) const;
      FMATRIX44&       operator*=  (const FMATRIX44& fm44Other);

      float            Element     (int nRow, int nColumn) const;
      void             Element     (int nRow, int nColumn, float fValue);
      FVECTOR4         Column      (int nColumn) const;
      void             Column      (int nColumn, const FVECTOR4& fv4Column);
      FVECTOR4         Row         (int nRow) const;
      FMATRIX44        Transpose   () const;
      FMATRIX44        Inverse     () const;
      float            Determinant () const;
      void             Decompose   (FPOINT3& fp3Position, FQUAT4& fq4Rotation, FDIAGONAL3& fd3Scale) const;
      FMATRIX33        Cartesian   () const;
      DMATRIX44        Double      () const;

      static FMATRIX44 Identity    ();
      static FMATRIX44 Translation (const FVECTOR3& fv3Offset);
      static FMATRIX44 Rotation    (const FQUAT4& fq4Rotation);
      static FMATRIX44 Scale       (const FDIAGONAL3& fd3Scale);
      static FMATRIX44 Compose     (const FPOINT3& fp3Position, const FQUAT4& fq4Rotation, const FDIAGONAL3& fd3Scale);
   };

   struct FCYLINDRICAL3
   {
      float         fAzimuth;
      float         fHeight;
      float         fRadius;

      FPOINT3       Point    () const;
      FQUAT4        Rotation () const;
      FMATRIX44     Frame    () const;
      DCYLINDRICAL3 Double   () const;
   };

   struct FGEOGRAPHIC3
   {
      float        fLatitude;
      float        fLongitude;
      float        fRadius;

      FPOINT3      Point    () const;
      FQUAT4       Rotation () const;
      FMATRIX44    Frame    () const;
      DGEOGRAPHIC3 Double   () const;
   };

   struct FSPHERE4
   {
      FPOINT3         fp3Center;
      float           fRadius;

      bool            IsEmpty    () const;
      bool            Contains   (const FPOINT3& fp3Location) const;
      bool            Intersects (const FSPHERE4& fs4Other) const;
      FSPHERE4        Extend     (const FPOINT3& fp3Location) const;
      FSPHERE4        Extend     (const FSPHERE4& fs4Other) const;
      FSPHERE4        Transform  (const FMATRIX44& fm44Transform) const;
      FBOX6           Box        () const;
      FELLIPSOID6     Ellipsoid  () const;
      DSPHERE4        Double     () const;

      static FSPHERE4 Empty      ();
   };

   struct FELLIPSOID6
   {
      FPOINT3            fp3Center;
      FDIAGONAL3         fd3Radius;

      bool               IsEmpty         () const;
      bool               Contains        (const FPOINT3& fp3Location) const;
      float              Scale           (const FPOINT3& fp3Location) const;
      float              Radius          (const FVECTOR3& fv3Direction) const;
      FPOINT3            Surface         (const FVECTOR3& fv3Direction) const;
      FVECTOR3           Normal          (const FPOINT3& fp3Location) const;
      float              Distance_Radial (const FPOINT3& fp3Location) const;
      float              Volume          () const;
      FBOX6              Box             () const;
      FSPHERE4           Sphere          () const;
      DELLIPSOID6        Double          () const;

      static FELLIPSOID6 Empty           ();
   };

   struct FBOX6
   {
      FPOINT3      fp3Minimum;
      FPOINT3      fp3Maximum;

      bool         IsEmpty    () const;
      bool         Contains   (const FPOINT3& fp3Location) const;
      bool         Intersects (const FBOX6& fb6Other) const;
      FBOX6        Extend     (const FPOINT3& fp3Location) const;
      FBOX6        Extend     (const FBOX6& fb6Other) const;
      FBOX6        Transform  (const FMATRIX44& fm44Transform) const;
      FPOINT3      Center     () const;
      FDIAGONAL3   Half       () const;
      FDIAGONAL3   Size       () const;
      FSPHERE4     Sphere     () const;
      DBOX6        Double     () const;

      static FBOX6 Empty      ();
      static FBOX6 Centered   (const FPOINT3& fp3Center, const FDIAGONAL3& fd3Half);
   };

   struct FRAY6
   {
      FPOINT3  fp3Origin;
      FVECTOR3 fv3Direction;

      FPOINT3  Point     (float fT) const;
      float    Closest   (const FPOINT3& fp3Location) const;
      float    Distance  (const FPOINT3& fp3Location) const;
      bool     Intersect (const FPLANE4& fl4Plane, float& fT) const;
      bool     Intersect (const FSPHERE4& fs4Sphere, float& fT) const;
      bool     Intersect (const FELLIPSOID6& fe6Ellipsoid, float& fT) const;
      bool     Intersect (const FBOX6& fb6Box, float& fT) const;
      FRAY6    Transform (const FMATRIX44& fm44Transform) const;
      DRAY6    Double    () const;
   };

   struct FPLANE4
   {
      FVECTOR3       fv3Normal;
      float          fDistance;

      float          Distance     (const FPOINT3& fp3Location) const;
      FPOINT3        Project      (const FPOINT3& fp3Location) const;
      FPLANE4        Unit         () const;
      FPLANE4        Transform    (const FMATRIX44& fm44Transform) const;
      DPLANE4        Double       () const;

      static FPLANE4 Point_Normal (const FPOINT3& fp3Location, const FVECTOR3& fv3Normal);
      static FPLANE4 Points       (const FPOINT3& fp3A, const FPOINT3& fp3B, const FPOINT3& fp3C);
   };
}

#endif
