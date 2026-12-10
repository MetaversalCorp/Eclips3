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

namespace ECLIPS3
{
   /****************************************************************************************************************************
   **                                                     Double -> Float                                                     **
   ****************************************************************************************************************************/

   FLOAT2 DOUBLE2::Float () const
   {
      FLOAT2 f2Result = { static_cast<float> (dX), static_cast<float> (dY) };

      return f2Result;
   }

   FLOAT3 DOUBLE3::Float () const
   {
      FLOAT3 f3Result = { static_cast<float> (dX), static_cast<float> (dY), static_cast<float> (dZ) };

      return f3Result;
   }

   FLOAT4 DOUBLE4::Float () const
   {
      FLOAT4 f4Result = { static_cast<float> (dX), static_cast<float> (dY), static_cast<float> (dZ), static_cast<float> (dW) };

      return f4Result;
   }

   FPOINT2 DPOINT2::Float () const
   {
      FPOINT2 fp2Result = { static_cast<float> (dX), static_cast<float> (dY) };

      return fp2Result;
   }

   FPOINT3 DPOINT3::Float () const
   {
      FPOINT3 fp3Result = { static_cast<float> (dX), static_cast<float> (dY), static_cast<float> (dZ) };

      return fp3Result;
   }

   FPOINT4 DPOINT4::Float () const
   {
      FPOINT4 fp4Result = { static_cast<float> (dX), static_cast<float> (dY), static_cast<float> (dZ), static_cast<float> (dW) };

      return fp4Result;
   }

   FVECTOR2 DVECTOR2::Float () const
   {
      FVECTOR2 fv2Result = { static_cast<float> (dX), static_cast<float> (dY) };

      return fv2Result;
   }

   FVECTOR3 DVECTOR3::Float () const
   {
      FVECTOR3 fv3Result = { static_cast<float> (dX), static_cast<float> (dY), static_cast<float> (dZ) };

      return fv3Result;
   }

   FVECTOR4 DVECTOR4::Float () const
   {
      FVECTOR4 fv4Result = { static_cast<float> (dX), static_cast<float> (dY), static_cast<float> (dZ), static_cast<float> (dW) };

      return fv4Result;
   }

   FDIAGONAL2 DDIAGONAL2::Float () const
   {
      FDIAGONAL2 fd2Result = { static_cast<float> (dX), static_cast<float> (dY) };

      return fd2Result;
   }

   FDIAGONAL3 DDIAGONAL3::Float () const
   {
      FDIAGONAL3 fd3Result = { static_cast<float> (dX), static_cast<float> (dY), static_cast<float> (dZ) };

      return fd3Result;
   }

   FDIAGONAL4 DDIAGONAL4::Float () const
   {
      FDIAGONAL4 fd4Result = { static_cast<float> (dX), static_cast<float> (dY), static_cast<float> (dZ), static_cast<float> (dW) };

      return fd4Result;
   }

   FQUAT4 DQUAT4::Float () const
   {
      FQUAT4 fq4Result = { static_cast<float> (dX), static_cast<float> (dY), static_cast<float> (dZ), static_cast<float> (dW) };

      return fq4Result;
   }

   FMATRIX33 DMATRIX33::Float () const
   {
      FMATRIX33 fm33Result;

      for (int nElement = 0; nElement < 9; nElement++)
         fm33Result.afElement[nElement] = static_cast<float> (adElement[nElement]);

      return fm33Result;
   }

   FMATRIX44 DMATRIX44::Float () const
   {
      FMATRIX44 fm44Result;

      for (int nElement = 0; nElement < 16; nElement++)
         fm44Result.afElement[nElement] = static_cast<float> (adElement[nElement]);

      return fm44Result;
   }

   FCYLINDRICAL3 DCYLINDRICAL3::Float () const
   {
      FCYLINDRICAL3 fc3Result = { static_cast<float> (dAzimuth), static_cast<float> (dHeight), static_cast<float> (dRadius) };

      return fc3Result;
   }

   FGEOGRAPHIC3 DGEOGRAPHIC3::Float () const
   {
      FGEOGRAPHIC3 fg3Result = { static_cast<float> (dLatitude), static_cast<float> (dLongitude), static_cast<float> (dRadius) };

      return fg3Result;
   }

   FSPHERE4 DSPHERE4::Float () const
   {
      FSPHERE4 fs4Result = { dp3Center.Float (), static_cast<float> (dRadius) };

      return fs4Result;
   }

   FELLIPSOID6 DELLIPSOID6::Float () const
   {
      FELLIPSOID6 fe6Result = { dp3Center.Float (), dd3Radius.Float () };

      return fe6Result;
   }

   FBOX6 DBOX6::Float () const
   {
      FBOX6 fb6Result = { dp3Minimum.Float (), dp3Maximum.Float () };

      return fb6Result;
   }

   FRAY6 DRAY6::Float () const
   {
      FRAY6 fr6Result = { dp3Origin.Float (), dv3Direction.Float () };

      return fr6Result;
   }

   FPLANE4 DPLANE4::Float () const
   {
      FPLANE4 fl4Result = { dv3Normal.Float (), static_cast<float> (dDistance) };

      return fl4Result;
   }

   /****************************************************************************************************************************
   **                                                     Float -> Double                                                     **
   ****************************************************************************************************************************/

   DOUBLE2 FLOAT2::Double () const
   {
      DOUBLE2 d2Result = { fX, fY };

      return d2Result;
   }

   DOUBLE3 FLOAT3::Double () const
   {
      DOUBLE3 d3Result = { fX, fY, fZ };

      return d3Result;
   }

   DOUBLE4 FLOAT4::Double () const
   {
      DOUBLE4 d4Result = { fX, fY, fZ, fW };

      return d4Result;
   }

   DPOINT2 FPOINT2::Double () const
   {
      DPOINT2 dp2Result = { fX, fY };

      return dp2Result;
   }

   DPOINT3 FPOINT3::Double () const
   {
      DPOINT3 dp3Result = { fX, fY, fZ };

      return dp3Result;
   }

   DPOINT4 FPOINT4::Double () const
   {
      DPOINT4 dp4Result = { fX, fY, fZ, fW };

      return dp4Result;
   }

   DVECTOR2 FVECTOR2::Double () const
   {
      DVECTOR2 dv2Result = { fX, fY };

      return dv2Result;
   }

   DVECTOR3 FVECTOR3::Double () const
   {
      DVECTOR3 dv3Result = { fX, fY, fZ };

      return dv3Result;
   }

   DVECTOR4 FVECTOR4::Double () const
   {
      DVECTOR4 dv4Result = { fX, fY, fZ, fW };

      return dv4Result;
   }

   DDIAGONAL2 FDIAGONAL2::Double () const
   {
      DDIAGONAL2 dd2Result = { fX, fY };

      return dd2Result;
   }

   DDIAGONAL3 FDIAGONAL3::Double () const
   {
      DDIAGONAL3 dd3Result = { fX, fY, fZ };

      return dd3Result;
   }

   DDIAGONAL4 FDIAGONAL4::Double () const
   {
      DDIAGONAL4 dd4Result = { fX, fY, fZ, fW };

      return dd4Result;
   }

   DQUAT4 FQUAT4::Double () const
   {
      DQUAT4 dq4Result = { fX, fY, fZ, fW };

      return dq4Result;
   }

   DMATRIX33 FMATRIX33::Double () const
   {
      DMATRIX33 dm33Result;

      for (int nElement = 0; nElement < 9; nElement++)
         dm33Result.adElement[nElement] = afElement[nElement];

      return dm33Result;
   }

   DMATRIX44 FMATRIX44::Double () const
   {
      DMATRIX44 dm44Result;

      for (int nElement = 0; nElement < 16; nElement++)
         dm44Result.adElement[nElement] = afElement[nElement];

      return dm44Result;
   }

   DCYLINDRICAL3 FCYLINDRICAL3::Double () const
   {
      DCYLINDRICAL3 dc3Result = { fAzimuth, fHeight, fRadius };

      return dc3Result;
   }

   DGEOGRAPHIC3 FGEOGRAPHIC3::Double () const
   {
      DGEOGRAPHIC3 dg3Result = { fLatitude, fLongitude, fRadius };

      return dg3Result;
   }

   DSPHERE4 FSPHERE4::Double () const
   {
      DSPHERE4 ds4Result = { fp3Center.Double (), fRadius };

      return ds4Result;
   }

   DELLIPSOID6 FELLIPSOID6::Double () const
   {
      DELLIPSOID6 de6Result = { fp3Center.Double (), fd3Radius.Double () };

      return de6Result;
   }

   DBOX6 FBOX6::Double () const
   {
      DBOX6 db6Result = { fp3Minimum.Double (), fp3Maximum.Double () };

      return db6Result;
   }

   DRAY6 FRAY6::Double () const
   {
      DRAY6 dr6Result = { fp3Origin.Double (), fv3Direction.Double () };

      return dr6Result;
   }

   DPLANE4 FPLANE4::Double () const
   {
      DPLANE4 dl4Result = { fv3Normal.Double (), fDistance };

      return dl4Result;
   }
}
