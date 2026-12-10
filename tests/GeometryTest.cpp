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
#include <cstddef>
#include <cstdio>

using namespace ECLIPS3;

static int s_nPass = 0;
static int s_nFail = 0;

static const double TOLERANCE_DOUBLE = 1e-12;
static const float  TOLERANCE_FLOAT  = 1e-5f;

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
   return std::fabs (dA - dB) <= TOLERANCE_DOUBLE;
}

static bool Near (float fA, float fB)
{
   return std::fabs (fA - fB) <= TOLERANCE_FLOAT;
}

static bool Near (const DVECTOR3& dv3A, const DVECTOR3& dv3B)
{
   return Near (dv3A.dX, dv3B.dX)  &&  Near (dv3A.dY, dv3B.dY)  &&  Near (dv3A.dZ, dv3B.dZ);
}

static bool Near (const DPOINT3& dp3A, const DPOINT3& dp3B)
{
   return Near (dp3A.dX, dp3B.dX)  &&  Near (dp3A.dY, dp3B.dY)  &&  Near (dp3A.dZ, dp3B.dZ);
}

static bool Near (const DQUAT4& dq4A, const DQUAT4& dq4B)
{
   return Near (dq4A.dX, dq4B.dX)  &&  Near (dq4A.dY, dq4B.dY)  &&  Near (dq4A.dZ, dq4B.dZ)  &&  Near (dq4A.dW, dq4B.dW);
}

static bool Near (const FVECTOR3& fv3A, const FVECTOR3& fv3B)
{
   return Near (fv3A.fX, fv3B.fX)  &&  Near (fv3A.fY, fv3B.fY)  &&  Near (fv3A.fZ, fv3B.fZ);
}

static bool Near (const DVECTOR4& dv4A, const DVECTOR4& dv4B)
{
   return Near (dv4A.dX, dv4B.dX)  &&  Near (dv4A.dY, dv4B.dY)  &&  Near (dv4A.dZ, dv4B.dZ)  &&  Near (dv4A.dW, dv4B.dW);
}

static bool Near (const DDIAGONAL3& dd3A, const DDIAGONAL3& dd3B)
{
   return Near (dd3A.dX, dd3B.dX)  &&  Near (dd3A.dY, dd3B.dY)  &&  Near (dd3A.dZ, dd3B.dZ);
}

static bool Near (const DMATRIX44& dm44A, const DMATRIX44& dm44B)
{
   bool bResult = true;

   for (int i = 0; i < 16; i++)
      bResult = bResult  &&  Near (dm44A.adElement[i], dm44B.adElement[i]);

   return bResult;
}

// The same rotation: q and -q are equal rotations.
static bool Near_Rotation (const DQUAT4& dq4A, const DQUAT4& dq4B)
{
   return Near (std::fabs (dq4A.Dot (dq4B)), 1.0);
}

static void Test_Point ()
{
   DPOINT3  dp3Start = { 1.0, 2.0, 3.0 };
   DPOINT3  dp3End   = { 4.0, 6.0, 3.0 };
   DVECTOR3 dv3Span  = dp3End - dp3Start;

   Check (Near (dv3Span, DVECTOR3 { 3.0, 4.0, 0.0 }), "point - point is the vector between them");
   Check (Near (dp3Start + dv3Span, dp3End), "point + vector moves the point");
   Check (Near (dp3End - dv3Span, dp3Start), "point - vector moves the point back");
   Check (Near (dp3Start.Distance (dp3End), 5.0), "distance");
   Check (Near (dp3Start.Distance_Squared (dp3End), 25.0), "distance squared");
   Check (Near (dp3Start.Interpolate (dp3End, 0.5), DPOINT3 { 2.5, 4.0, 3.0 }), "point interpolate halfway");

   DPOINT4 dp4Start  = dp3Start.Homogeneous ();
   DPOINT4 dp4Scaled = { 2.0, 4.0, 6.0, 2.0 };

   Check (Near (dp4Start.dW, 1.0), "homogeneous point has w = 1");
   Check (Near (dp4Start.Cartesian (), dp3Start), "homogeneous point round trip");
   Check (Near (dp4Scaled.Cartesian (), dp3Start), "homogeneous point divides by w");
   Check (Near (dp4Start.Vector ().dW, 0.0), "a point's offset from the origin has w = 0");
}

static void Test_Vector ()
{
   DVECTOR3 dv3X    = { 1.0, 0.0, 0.0 };
   DVECTOR3 dv3Y    = { 0.0, 1.0, 0.0 };
   DVECTOR3 dv3Zero = { 0.0, 0.0, 0.0 };
   DVECTOR2 dv2X    = { 1.0, 0.0 };
   DVECTOR2 dv2Y    = { 0.0, 1.0 };

   Check (Near (dv3X.Cross (dv3Y), DVECTOR3 { 0.0, 0.0, 1.0 }), "X cross Y is Z (right-handed)");
   Check (Near (dv3X.Dot (dv3Y), 0.0), "perpendicular dot is zero");
   Check (Near (DVECTOR3 { 3.0, 4.0, 0.0 }.Length (), 5.0), "length");
   Check (Near (DVECTOR3 { 3.0, 4.0, 0.0 }.Unit ().Length (), 1.0), "unit has length 1");
   Check (Near (dv3Zero.Unit (), dv3Zero), "a zero vector stays zero");
   Check (Near (dv2X.Cross (dv2Y), 1.0), "2D cross is the signed area");
   Check (Near (dv3X.Homogeneous ().dW, 0.0), "homogeneous vector has w = 0");
   Check (Near (dv3X.Homogeneous ().Point ().dW, 1.0), "the origin moved by a vector has w = 1");
   Check (Near ((dv3X * 2.0 - dv3Y / 0.5), DVECTOR3 { 2.0, -2.0, 0.0 }), "scale and divide");
}

static void Test_Diagonal ()
{
   DDIAGONAL3 dd3Scale    = { 2.0, 4.0, 0.0 };
   DDIAGONAL3 dd3Inverse  = dd3Scale.Inverse ();
   DDIAGONAL3 dd3Identity = DDIAGONAL3::Identity ();

   Check (Near (dd3Inverse.dX, 0.5)  &&  Near (dd3Inverse.dY, 0.25), "diagonal inverse");
   Check (Near (dd3Inverse.dZ, 0.0), "a zero axis stays zero in the inverse");
   Check (Near (dd3Identity.dX, 1.0)  &&  Near (dd3Identity.dY, 1.0)  &&  Near (dd3Identity.dZ, 1.0), "identity is all ones");
   Check (Near (dd3Scale * DPOINT3 { 1.0, 1.0, 1.0 }, DPOINT3 { 2.0, 4.0, 0.0 }), "diagonal applies to a point");
   Check (Near (dd3Scale * DVECTOR3 { 1.0, 1.0, 1.0 }, DVECTOR3 { 2.0, 4.0, 0.0 }), "diagonal applies to a vector");
   Check (Near (DDIAGONAL3 { 2.0, 3.0, 4.0 }.Determinant (), 24.0), "determinant");
   Check (Near (DDIAGONAL3 { 2.0, 3.0, 4.0 }.Maximum (), 4.0), "maximum");
   Check (Near (DDIAGONAL3 { 2.0, 3.0, 4.0 }.Minimum (), 2.0), "minimum");
   Check (Near (dd3Scale.Homogeneous ().dW, 1.0), "homogeneous diagonal has w = 1");
}

static void Test_Quaternion ()
{
   DVECTOR3 dv3X = { 1.0, 0.0, 0.0 };
   DVECTOR3 dv3Y = { 0.0, 1.0, 0.0 };
   DVECTOR3 dv3Z = { 0.0, 0.0, 1.0 };
   DQUAT4   dq4Quarter_Z = DQUAT4::Axis_Angle (dv3Z, PI / 2.0);
   DQUAT4   dq4Quarter_X = DQUAT4::Axis_Angle (dv3X, PI / 2.0);
   DQUAT4   dq4Identity = DQUAT4::Identity ();

   Check (Near (dq4Quarter_Z.Rotate (dv3X), dv3Y), "a quarter turn about Z takes X to Y");
   Check (Near (dq4Quarter_Z.Rotate (DPOINT3 { 1.0, 0.0, 5.0 }), DPOINT3 { 0.0, 1.0, 5.0 }), "a point rotates about the origin");
   Check (Near ((dq4Quarter_X * dq4Quarter_Z).Rotate (dv3X), dq4Quarter_X.Rotate (dq4Quarter_Z.Rotate (dv3X))), "q1 * q2 applies q2 first");
   Check (Near ((dq4Quarter_Z * dq4Quarter_Z.Inverse ()), dq4Identity), "q * inverse is the identity");
   Check (Near (dq4Quarter_Z.Conjugate (), dq4Quarter_Z.Inverse ()), "a unit quaternion's inverse is its conjugate");
   Check (Near (DQUAT4::Arc (dv3X, dv3Y).Rotate (dv3X), dv3Y), "arc turns one direction onto another");
   Check (Near (DQUAT4::Arc (dv3X, dv3X * 3.0), dq4Identity), "arc between equal directions is the identity");
   Check (Near (DQUAT4::Arc (dv3X, -dv3X).Rotate (dv3X), -dv3X), "arc between opposite directions is a half turn");
   Check (Near (dq4Identity.Interpolate (dq4Quarter_Z, 0.5), DQUAT4::Axis_Angle (dv3Z, PI / 4.0)), "interpolate halfway is half the angle");
   Check (Near (dq4Identity.Interpolate (DQUAT4 { -dq4Quarter_Z.dX, -dq4Quarter_Z.dY, -dq4Quarter_Z.dZ, -dq4Quarter_Z.dW }, 0.5), DQUAT4::Axis_Angle (dv3Z, PI / 4.0)), "interpolate takes the shorter arc");
   Check (Near (DQUAT4 { 0.0, 0.0, 0.0, 2.0 }.Unit (), dq4Identity), "unit");
}

static void Test_Float ()
{
   DVECTOR3 dv3Source    = { 1.5, -2.25, 3.125 };
   FVECTOR3 fv3Converted = dv3Source.Float ();
   FQUAT4   fq4Quarter_Z = FQUAT4::Axis_Angle (FVECTOR3 { 0.0f, 0.0f, 1.0f }, static_cast<float> (PI / 2.0));

   Check (Near (fv3Converted, FVECTOR3 { 1.5f, -2.25f, 3.125f }), "double to float");
   Check (Near (fv3Converted.Double (), dv3Source), "float to double round trip");
   Check (Near (fq4Quarter_Z.Rotate (FVECTOR3 { 1.0f, 0.0f, 0.0f }), FVECTOR3 { 0.0f, 1.0f, 0.0f }), "float quarter turn about Z takes X to Y");
   Check (Near ((FPOINT3 { 4.0f, 6.0f, 3.0f } - FPOINT3 { 1.0f, 2.0f, 3.0f }).Length (), 5.0f), "float point - point");
}

static void Test_Angle ()
{
   DVECTOR3 dv3X      = { 1.0, 0.0, 0.0 };
   DVECTOR3 dv3Y      = { 0.0, 1.0, 0.0 };
   DVECTOR3 dv3Slope  = { 1.0, 1.0, 0.0 };
   DVECTOR3 dv3Normal = { 0.0, 1.0, 0.0 };

   Check (Near (Radians (180.0), PI), "radians");
   Check (Near (Degrees (HALF_PI), 90.0), "degrees");
   Check (Near (Angle_Wrap (1.5 * PI), -HALF_PI), "wrap above PI");
   Check (Near (Angle_Wrap (-PI), PI), "wrap -PI to PI");
   Check (Near (Angle_Wrap (5.0 * TWO_PI + 0.25), 0.25), "wrap many turns");
   Check (Near (dv3X.Angle (dv3Y), HALF_PI), "angle between X and Y");
   Check (Near (dv3X.Angle (-dv3X), PI), "angle between opposites");
   Check (Near (dv3Slope.Project (dv3X), dv3X), "project onto X");
   Check (Near (dv3Slope.Reject (dv3X), dv3Y), "reject from X");
   Check (Near (dv3Slope.Reflect (dv3Normal), DVECTOR3 { 1.0, -1.0, 0.0 }), "reflect across a plane");
   Check (Near (dv3Slope.Perpendicular ().Dot (dv3Slope), 0.0)  &&  Near (dv3Slope.Perpendicular ().Length (), 1.0), "perpendicular is unit and at right angles");
   Check (Near (DVECTOR2 { 1.0, 0.0 }.Perpendicular ().dY, 1.0), "2D perpendicular turns left");
}

static void Test_Quaternion_More ()
{
   DVECTOR3 dv3Axis = DVECTOR3 { 1.0, 2.0, 3.0 }.Unit ();
   DQUAT4   dq4Turn = DQUAT4::Axis_Angle (dv3Axis, 0.7);
   DQUAT4   dq4Face = DQUAT4::Basis (DVECTOR3 { 0.0, 1.0, 0.0 }, DVECTOR3 { 0.0, 0.0, 1.0 });

   Check (Near (dq4Turn.Axis (), dv3Axis), "axis");
   Check (Near (dq4Turn.Angle (), 0.7), "angle");
   Check (Near (dq4Face.Rotate (DVECTOR3 { 1.0, 0.0, 0.0 }), DVECTOR3 { 0.0, 1.0, 0.0 }), "basis turns X onto the forward axis");
   Check (Near (dq4Face.Rotate (DVECTOR3 { 0.0, 0.0, 1.0 }), DVECTOR3 { 0.0, 0.0, 1.0 }), "basis keeps Z up");
   Check (Near (DQUAT4::Basis (DVECTOR3 { 1.0, 0.0, 0.0 }, DVECTOR3 { 1.0, 0.0, 1.0 }).Rotate (DVECTOR3 { 0.0, 0.0, 1.0 }), DVECTOR3 { 0.0, 0.0, 1.0 }), "basis tips Z as close as it can");
}

static void Test_Matrix ()
{
   DPOINT3    dp3Position = { 1.0, -2.0, 3.0 };
   DQUAT4     dq4Rotation = DQUAT4::Axis_Angle (DVECTOR3 { 1.0, 2.0, 3.0 }.Unit (), 0.7);
   DDIAGONAL3 dd3Scale    = { 2.0, 3.0, 4.0 };
   DMATRIX44  dm44Compose = DMATRIX44::Compose (dp3Position, dq4Rotation, dd3Scale);
   DVECTOR3   dv3Sample   = { 0.3, -0.5, 0.8 };
   DPOINT3    dp3Back     = { 0.0, 0.0, 0.0 };
   DQUAT4     dq4Back     = DQUAT4::Identity ();
   DDIAGONAL3 dd3Back     = DDIAGONAL3::Identity ();

   dm44Compose.Decompose (dp3Back, dq4Back, dd3Back);

   Check (Near (dp3Back, dp3Position)  &&  Near_Rotation (dq4Back, dq4Rotation)  &&  Near (dd3Back, dd3Scale), "compose then decompose");
   Check (Near (dm44Compose * dm44Compose.Inverse (), DMATRIX44::Identity ()), "matrix times its inverse");
   Check (Near (dm44Compose.Determinant (), 24.0), "determinant is the volume scale");
   Check (Near (DMATRIX33::Rotation (dq4Rotation) * dv3Sample, dq4Rotation.Rotate (dv3Sample)), "matrix and quaternion rotate alike");
   Check (Near (dm44Compose.Float () * dv3Sample.Float (), (dm44Compose * dv3Sample).Float ()), "float matrix agrees with double");
   Check (Near (dm44Compose * DPOINT3 { 0.0, 0.0, 0.0 }, dp3Position), "a point takes the translation");
   Check (Near (dm44Compose * DVECTOR3 { 1.0, 0.0, 0.0 }, dq4Rotation.Rotate (DVECTOR3 { 2.0, 0.0, 0.0 })), "a vector does not");
   Check (Near (DMATRIX44::Translation (DVECTOR3 { 5.0, 6.0, 7.0 }).Column (3), DVECTOR4 { 5.0, 6.0, 7.0, 1.0 }), "translation is column 3");
   Check (Near (DMATRIX33::Rotation (dq4Rotation).Transpose ().Homogeneous (), DMATRIX33::Rotation (dq4Rotation).Inverse ().Homogeneous ()), "a rotation's transpose is its inverse");
   Check (Near (DMATRIX33::Scale (DDIAGONAL3 { 1.0, 0.0, 1.0 }).Inverse ().Homogeneous (), DMATRIX44::Scale (DDIAGONAL3 { 0.0, 0.0, 0.0 })), "a singular matrix inverts to zeros");
}

static void Test_Coordinate ()
{
   DGEOGRAPHIC3  dg3Origin   = { 0.0, 0.0, 10.0 };
   DMATRIX44     dm44Frame   = dg3Origin.Frame ();
   DGEOGRAPHIC3  dg3Place    = { 0.3, 1.2, 5.0 };
   DGEOGRAPHIC3  dg3Back     = dg3Place.Point ().Geographic ();
   DCYLINDRICAL3 dc3Place    = { 1.2, -4.0, 5.0 };
   DCYLINDRICAL3 dc3Back     = dc3Place.Point ().Cylindrical ();
   DGEOGRAPHIC3  dg3Inside   = { 0.0, 0.0, -10.0 };

   Check (Near (dg3Origin.Point (), DPOINT3 { 10.0, 0.0, 0.0 }), "latitude 0, longitude 0 is on +X");
   Check (Near (dm44Frame.Column (0), DVECTOR4 { 0.0, 1.0, 0.0, 0.0 }), "east is +Y there");
   Check (Near (dm44Frame.Column (1), DVECTOR4 { 0.0, 0.0, 1.0, 0.0 }), "north is +Z there");
   Check (Near (dm44Frame.Column (2), DVECTOR4 { 1.0, 0.0, 0.0, 0.0 }), "up is +X there");
   Check (Near (dm44Frame.Column (3), DVECTOR4 { 10.0, 0.0, 0.0, 1.0 }), "the frame sits on the point");
   Check (Near (DGEOGRAPHIC3 { HALF_PI, 0.0, 10.0 }.Point (), DPOINT3 { 0.0, 0.0, 10.0 }), "latitude 90 is the north pole");
   Check (Near (dg3Back.dLatitude, dg3Place.dLatitude)  &&  Near (dg3Back.dLongitude, dg3Place.dLongitude)  &&  Near (dg3Back.dRadius, dg3Place.dRadius), "geographic round trip");
   Check (Near (dc3Back.dAzimuth, dc3Place.dAzimuth)  &&  Near (dc3Back.dHeight, dc3Place.dHeight)  &&  Near (dc3Back.dRadius, dc3Place.dRadius), "cylindrical round trip");
   Check (Near (DCYLINDRICAL3 { 1.2, 0.0, 5.0 }.Frame (), DGEOGRAPHIC3 { 0.0, 1.2, 5.0 }.Frame ()), "cylindrical is geographic at latitude 0");
   Check (Near (dg3Inside.Point (), dg3Origin.Point ()), "inside is the same point");
   Check (Near (dg3Inside.Rotation ().Rotate (DVECTOR3 { 0.0, 0.0, 1.0 }), DVECTOR3 { -1.0, 0.0, 0.0 }), "inside, up faces the centre");
   Check (Near (dg3Inside.Rotation ().Rotate (DVECTOR3 { 1.0, 0.0, 0.0 }), DVECTOR3 { 0.0, -1.0, 0.0 }), "inside, x is reversed");
}

static void Test_Shape ()
{
   DSPHERE4 ds4Grown  = DSPHERE4::Empty ().Extend (DPOINT3 { 0.0, 0.0, 0.0 }).Extend (DPOINT3 { 2.0, 0.0, 0.0 });
   DSPHERE4 ds4Ball   = { { 0.0, 0.0, 0.0 }, 2.0 };
   DBOX6    db6Grown  = DBOX6::Empty ().Extend (DPOINT3 { -1.0, -2.0, -3.0 }).Extend (DPOINT3 { 1.0, 2.0, 3.0 });
   DBOX6    db6Turned = db6Grown.Transform (DMATRIX44::Rotation (DQUAT4::Axis_Angle (DVECTOR3 { 0.0, 0.0, 1.0 }, HALF_PI)));
   DPLANE4  dl4Plane  = DPLANE4::Points (DPOINT3 { 0.0, 0.0, 1.0 }, DPOINT3 { 1.0, 0.0, 1.0 }, DPOINT3 { 0.0, 1.0, 1.0 });
   DRAY6    dr6Down   = { { 0.0, 0.0, 10.0 }, { 0.0, 0.0, -1.0 } };
   DRAY6    dr6Across = { { -10.0, 0.0, 0.0 }, { 1.0, 0.0, 0.0 } };
   double   dT        = 0.0;

   Check (DSPHERE4::Empty ().IsEmpty ()  &&  !DSPHERE4::Empty ().Contains (DPOINT3 { 0.0, 0.0, 0.0 }), "an empty sphere holds nothing");
   Check (Near (ds4Grown.dp3Center, DPOINT3 { 1.0, 0.0, 0.0 })  &&  Near (ds4Grown.dRadius, 1.0), "sphere grows to hold two points");
   Check (Near (ds4Ball.Transform (DMATRIX44::Scale (DDIAGONAL3 { 1.0, 3.0, 2.0 })).dRadius, 6.0), "a scaled sphere takes the longest axis");
   Check (DBOX6::Empty ().IsEmpty (), "an empty box holds nothing");
   Check (Near (db6Grown.Half (), DDIAGONAL3 { 1.0, 2.0, 3.0 })  &&  Near (db6Grown.Center (), DPOINT3 { 0.0, 0.0, 0.0 }), "box grows to hold two points");
   Check (Near (db6Turned.Half (), DDIAGONAL3 { 2.0, 1.0, 3.0 }), "a turned box swaps its widths");
   Check (db6Grown.Contains (DPOINT3 { 0.5, 1.5, -2.5 })  &&  !db6Grown.Contains (DPOINT3 { 1.5, 0.0, 0.0 }), "box contains");
   Check (Near (dl4Plane.dv3Normal, DVECTOR3 { 0.0, 0.0, 1.0 })  &&  Near (dl4Plane.Distance (DPOINT3 { 5.0, 5.0, 3.0 }), 2.0), "plane through three points");
   Check (Near (dl4Plane.Transform (DMATRIX44::Translation (DVECTOR3 { 0.0, 0.0, 5.0 })).Distance (DPOINT3 { 0.0, 0.0, 6.0 }), 0.0), "a moved plane");
   Check (Near (dl4Plane.Project (DPOINT3 { 2.0, 3.0, 9.0 }), DPOINT3 { 2.0, 3.0, 1.0 }), "project onto a plane");
   Check (dr6Down.Intersect (dl4Plane, dT)  &&  Near (dT, 9.0), "ray meets a plane");
   Check (dr6Across.Intersect (ds4Ball, dT)  &&  Near (dT, 8.0), "ray meets a sphere");
   Check (DRAY6 { { 0.0, 0.0, 0.0 }, { 1.0, 0.0, 0.0 } }.Intersect (ds4Ball, dT)  &&  Near (dT, 2.0), "from inside, the exit");
   Check (dr6Across.Intersect (db6Grown, dT)  &&  Near (dT, 9.0), "ray meets a box");
   Check (!DRAY6 { { -10.0, 5.0, 0.0 }, { 1.0, 0.0, 0.0 } }.Intersect (db6Grown, dT), "ray misses a box");
   Check (Near (dr6Across.Distance (DPOINT3 { 0.0, 4.0, 0.0 }), 4.0), "distance from a ray");
}

static void Test_Ellipsoid ()
{
   DELLIPSOID6 de6Earth = { { 0.0, 0.0, 0.0 }, { 6378137.0, 6378137.0, 6356752.3 } };
   DELLIPSOID6 de6Long  = { { 0.0, 0.0, 0.0 }, { 2.0, 1.0, 1.0 } };
   DELLIPSOID6 de6Flat  = { { 0.0, 0.0, 0.0 }, { 1.0, 1.0, 0.0 } };
   double      dT       = 0.0;

   Check (de6Earth.Contains (DPOINT3 { 0.0, 0.0, 6356000.0 })  &&  !de6Earth.Contains (DPOINT3 { 0.0, 0.0, 6357000.0 }), "the poles are flattened");
   Check (de6Earth.Contains (DPOINT3 { 6378000.0, 0.0, 0.0 }), "the equator bulges");
   Check (Near (de6Earth.Radius (DVECTOR3 { 0.0, 0.0, -5.0 }) / 6356752.3, 1.0)  &&  Near (de6Earth.Radius (DVECTOR3 { 0.0, 3.0, 0.0 }) / 6378137.0, 1.0), "radius along an axis");
   Check (Near (de6Long.Scale (DPOINT3 { 4.0, 0.0, 0.0 }), 2.0)  &&  Near (de6Long.Scale (de6Long.Surface (DVECTOR3 { 1.0, 2.0, 3.0 })), 1.0), "scale is 1 on the surface");
   Check (Near (de6Long.Normal (DPOINT3 { std::sqrt (2.0), std::sqrt (0.5), 0.0 }), DVECTOR3 { 1.0, 2.0, 0.0 }.Unit ()), "normal is the gradient");
   Check (Near (de6Long.Distance_Radial (DPOINT3 { 5.0, 0.0, 0.0 }), 3.0)  &&  Near (de6Long.Distance_Radial (DPOINT3 { 0.0, -0.25, 0.0 }), -0.75)  &&  Near (de6Long.Distance_Radial (DPOINT3 { 0.0, 0.0, 0.0 }), -1.0), "radial distance outside, inside and at the centre");
   Check (Near (de6Long.Distance_Radial (de6Long.Surface (DVECTOR3 { 1.0, 2.0, 3.0 }) + DVECTOR3 { 1.0, 2.0, 3.0 }.Unit () * 2.0), 2.0), "radial distance along a slanted line");
   Check (std::abs (de6Earth.Distance_Radial (de6Earth.Surface (DVECTOR3 { 4.0, 3.0, 5.0 }) + DVECTOR3 { 4.0, 3.0, 5.0 }.Unit () * 400000.0) - 400000.0) < 1e-6  &&  std::abs (de6Earth.Distance_Radial (DPOINT3 { 0.0, 0.0, 6356752.3 + 400000.0 }) - 400000.0) < 1e-6, "radial height above the Earth");
   Check (de6Long.Distance_Radial (DPOINT3 { 3.0, 1.0, 0.0 }) > (DPOINT3 { 3.0, 1.0, 0.0 } - DPOINT3 { 1.9, std::sqrt (1.0 - 1.9 * 1.9 / 4.0), 0.0 }).Length (), "off the axes, longer than the way to a nearer surface point");
   Check (std::isinf (DELLIPSOID6::Empty ().Distance_Radial (DPOINT3 { 0.0, 0.0, 0.0 })), "nothing is near an empty ellipsoid");
   Check (Near (de6Long.Volume (), 8.0 * PI / 3.0), "volume");
   Check (Near (de6Long.Sphere ().dRadius, 2.0)  &&  Near (de6Long.Box ().Half (), DDIAGONAL3 { 2.0, 1.0, 1.0 }), "bounding sphere and box");
   Check (DRAY6 { { -10.0, 0.0, 0.0 }, { 1.0, 0.0, 0.0 } }.Intersect (de6Long, dT)  &&  Near (dT, 8.0), "ray meets the long end");
   Check (DRAY6 { { 0.0, 0.0, -10.0 }, { 0.0, 0.0, 2.0 } }.Intersect (de6Long, dT)  &&  Near (dT, 4.5), "ray meets the short side");
   Check (de6Flat.Contains (DPOINT3 { 0.5, 0.0, 0.0 })  &&  !de6Flat.Contains (DPOINT3 { 0.0, 0.0, 0.1 })  &&  Near (de6Flat.Radius (DVECTOR3 { 0.0, 0.0, 1.0 }), 0.0), "a flat ellipsoid is a disk");
   Check (DSPHERE4 { { 1.0, 2.0, 3.0 }, 5.0 }.Ellipsoid ().Contains (DPOINT3 { 1.0, 2.0, 7.9 }), "a sphere is an ellipsoid");
   Check (DELLIPSOID6::Empty ().IsEmpty ()  &&  !DELLIPSOID6::Empty ().Contains (DPOINT3 { 0.0, 0.0, 0.0 }), "an empty ellipsoid holds nothing");
}

static void Test_Layout ()
{
   Check (sizeof (DPOINT3) == 3 * sizeof (double), "DPOINT3 is three doubles");
   Check (sizeof (FQUAT4) == 4 * sizeof (float), "FQUAT4 is four floats");
   Check (offsetof (DQUAT4, dW) == 3 * sizeof (double), "members are contiguous, w last");
}

int main ()
{
   std::printf ("Geometry tests\n");

   Test_Point ();
   Test_Vector ();
   Test_Diagonal ();
   Test_Quaternion ();
   Test_Float ();
   Test_Angle ();
   Test_Quaternion_More ();
   Test_Matrix ();
   Test_Coordinate ();
   Test_Shape ();
   Test_Ellipsoid ();
   Test_Layout ();

   std::printf ("%d passed, %d failed\n", s_nPass, s_nFail);

   return s_nFail == 0 ? 0 : 1;
}
