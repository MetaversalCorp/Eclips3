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
   **                                                         DMATRIX33                                                        **
   ****************************************************************************************************************************/

   DMATRIX33 DMATRIX33::operator* (const DMATRIX33& dm33Other) const
   {
      DMATRIX33 dm33Result;

      for (int nColumn = 0; nColumn < 3; nColumn++)
      {
         for (int nRow = 0; nRow < 3; nRow++)
            dm33Result.adElement[nColumn * 3 + nRow] = Row (nRow).Dot (dm33Other.Column (nColumn));
      }

      return dm33Result;
   }

   DVECTOR3 DMATRIX33::operator* (const DVECTOR3& dv3Direction) const
   {
      DVECTOR3 dv3Result =
      {
         adElement[0] * dv3Direction.dX + adElement[3] * dv3Direction.dY + adElement[6] * dv3Direction.dZ,
         adElement[1] * dv3Direction.dX + adElement[4] * dv3Direction.dY + adElement[7] * dv3Direction.dZ,
         adElement[2] * dv3Direction.dX + adElement[5] * dv3Direction.dY + adElement[8] * dv3Direction.dZ,
      };

      return dv3Result;
   }

   DPOINT3 DMATRIX33::operator* (const DPOINT3& dp3Location) const
   {
      return (*this * dp3Location.Vector ()).Point ();
   }

   DMATRIX33& DMATRIX33::operator*= (const DMATRIX33& dm33Other)
   {
      *this = *this * dm33Other;

      return *this;
   }

   double DMATRIX33::Element (int nRow, int nColumn) const
   {
      return adElement[nColumn * 3 + nRow];
   }

   void DMATRIX33::Element (int nRow, int nColumn, double dValue)
   {
      adElement[nColumn * 3 + nRow] = dValue;
   }

   DVECTOR3 DMATRIX33::Column (int nColumn) const
   {
      DVECTOR3 dv3Result = { adElement[nColumn * 3], adElement[nColumn * 3 + 1], adElement[nColumn * 3 + 2] };

      return dv3Result;
   }

   void DMATRIX33::Column (int nColumn, const DVECTOR3& dv3Column)
   {
      adElement[nColumn * 3]     = dv3Column.dX;
      adElement[nColumn * 3 + 1] = dv3Column.dY;
      adElement[nColumn * 3 + 2] = dv3Column.dZ;
   }

   DVECTOR3 DMATRIX33::Row (int nRow) const
   {
      DVECTOR3 dv3Result = { adElement[nRow], adElement[3 + nRow], adElement[6 + nRow] };

      return dv3Result;
   }

   DMATRIX33 DMATRIX33::Transpose () const
   {
      DMATRIX33 dm33Result;

      for (int nColumn = 0; nColumn < 3; nColumn++)
         dm33Result.Column (nColumn, Row (nColumn));

      return dm33Result;
   }

   // The rows of the inverse are the cross products of column pairs, over the
   // determinant.
   DMATRIX33 DMATRIX33::Inverse () const
   {
      DMATRIX33 dm33Result   = { { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 } };
      DVECTOR3  dv3Column0   = Column (0);
      DVECTOR3  dv3Column1   = Column (1);
      DVECTOR3  dv3Column2   = Column (2);
      double    dDeterminant = dv3Column0.Dot (dv3Column1.Cross (dv3Column2));

      if (dDeterminant != 0.0)
      {
         dm33Result = Basis (dv3Column1.Cross (dv3Column2) / dDeterminant, dv3Column2.Cross (dv3Column0) / dDeterminant, dv3Column0.Cross (dv3Column1) / dDeterminant).Transpose ();
      }

      return dm33Result;
   }

   double DMATRIX33::Determinant () const
   {
      return Column (0).Dot (Column (1).Cross (Column (2)));
   }

   double DMATRIX33::Trace () const
   {
      return adElement[0] + adElement[4] + adElement[8];
   }

   // Scale is each column's length, rotation the columns made unit. A column of
   // zero length is rebuilt from the other two, so a flattened axis still turns
   // with the rest.
   void DMATRIX33::Decompose (DQUAT4& dq4Rotation, DDIAGONAL3& dd3Scale) const
   {
      DVECTOR3 dv3X = Column (0);
      DVECTOR3 dv3Y = Column (1);
      DVECTOR3 dv3Z = Column (2);

      dd3Scale = { dv3X.Length (), dv3Y.Length (), dv3Z.Length () };

      if (Determinant () < 0.0)
         dd3Scale.dX = -dd3Scale.dX;

      if (dd3Scale.dX != 0.0)
         dv3X /= dd3Scale.dX;
      if (dd3Scale.dY != 0.0)
         dv3Y /= dd3Scale.dY;
      if (dd3Scale.dZ != 0.0)
         dv3Z /= dd3Scale.dZ;

      if (dd3Scale.dX == 0.0)
         dv3X = dv3Y.Cross (dv3Z).Unit ();
      if (dd3Scale.dY == 0.0)
         dv3Y = dv3Z.Cross (dv3X).Unit ();
      if (dd3Scale.dZ == 0.0)
         dv3Z = dv3X.Cross (dv3Y).Unit ();

      double d00    = dv3X.dX;
      double d10    = dv3X.dY;
      double d20    = dv3X.dZ;
      double d01    = dv3Y.dX;
      double d11    = dv3Y.dY;
      double d21    = dv3Y.dZ;
      double d02    = dv3Z.dX;
      double d12    = dv3Z.dY;
      double d22    = dv3Z.dZ;
      double dTrace = d00 + d11 + d22;
      double dS;

      if (dTrace > 0.0)
      {
         dS = 0.5 / std::sqrt (dTrace + 1.0);
         dq4Rotation = { (d21 - d12) * dS, (d02 - d20) * dS, (d10 - d01) * dS, 0.25 / dS };
      }
      else if (d00 > d11  &&  d00 > d22)
      {
         dS = 2.0 * std::sqrt (1.0 + d00 - d11 - d22);
         dq4Rotation = { 0.25 * dS, (d01 + d10) / dS, (d02 + d20) / dS, (d21 - d12) / dS };
      }
      else if (d11 > d22)
      {
         dS = 2.0 * std::sqrt (1.0 + d11 - d00 - d22);
         dq4Rotation = { (d01 + d10) / dS, 0.25 * dS, (d12 + d21) / dS, (d02 - d20) / dS };
      }
      else
      {
         dS = 2.0 * std::sqrt (1.0 + d22 - d00 - d11);
         dq4Rotation = { (d02 + d20) / dS, (d12 + d21) / dS, 0.25 * dS, (d10 - d01) / dS };
      }

      dq4Rotation = dq4Rotation.Unit ();
   }

   DMATRIX44 DMATRIX33::Homogeneous () const
   {
      DMATRIX44 dm44Result = DMATRIX44::Identity ();

      for (int nColumn = 0; nColumn < 3; nColumn++)
         dm44Result.Column (nColumn, Column (nColumn).Homogeneous ());

      return dm44Result;
   }

   DMATRIX33 DMATRIX33::Identity ()
   {
      DMATRIX33 dm33Result = { { 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0 } };

      return dm33Result;
   }

   DMATRIX33 DMATRIX33::Rotation (const DQUAT4& dq4Rotation)
   {
      double dXX = 2.0 * dq4Rotation.dX * dq4Rotation.dX;
      double dXY = 2.0 * dq4Rotation.dX * dq4Rotation.dY;
      double dXZ = 2.0 * dq4Rotation.dX * dq4Rotation.dZ;
      double dXW = 2.0 * dq4Rotation.dX * dq4Rotation.dW;
      double dYY = 2.0 * dq4Rotation.dY * dq4Rotation.dY;
      double dYZ = 2.0 * dq4Rotation.dY * dq4Rotation.dZ;
      double dYW = 2.0 * dq4Rotation.dY * dq4Rotation.dW;
      double dZZ = 2.0 * dq4Rotation.dZ * dq4Rotation.dZ;
      double dZW = 2.0 * dq4Rotation.dZ * dq4Rotation.dW;

      // Each line is a column.
      DMATRIX33 dm33Result =
      {
         {
            1.0 - dYY - dZZ, dXY + dZW,       dXZ - dYW,
            dXY - dZW,       1.0 - dXX - dZZ, dYZ + dXW,
            dXZ + dYW,       dYZ - dXW,       1.0 - dXX - dYY,
         }
      };

      return dm33Result;
   }

   DMATRIX33 DMATRIX33::Scale (const DDIAGONAL3& dd3Scale)
   {
      DMATRIX33 dm33Result = { { dd3Scale.dX, 0.0, 0.0, 0.0, dd3Scale.dY, 0.0, 0.0, 0.0, dd3Scale.dZ } };

      return dm33Result;
   }

   DMATRIX33 DMATRIX33::Compose (const DQUAT4& dq4Rotation, const DDIAGONAL3& dd3Scale)
   {
      DMATRIX33 dm33Result = Rotation (dq4Rotation);

      dm33Result.Column (0, dm33Result.Column (0) * dd3Scale.dX);
      dm33Result.Column (1, dm33Result.Column (1) * dd3Scale.dY);
      dm33Result.Column (2, dm33Result.Column (2) * dd3Scale.dZ);

      return dm33Result;
   }

   DMATRIX33 DMATRIX33::Basis (const DVECTOR3& dv3AxisX, const DVECTOR3& dv3AxisY, const DVECTOR3& dv3AxisZ)
   {
      DMATRIX33 dm33Result;

      dm33Result.Column (0, dv3AxisX);
      dm33Result.Column (1, dv3AxisY);
      dm33Result.Column (2, dv3AxisZ);

      return dm33Result;
   }

   /****************************************************************************************************************************
   **                                                        DMATRIX44                                                        **
   ****************************************************************************************************************************/

   DMATRIX44 DMATRIX44::operator* (const DMATRIX44& dm44Other) const
   {
      DMATRIX44 dm44Result;

      for (int nColumn = 0; nColumn < 4; nColumn++)
      {
         for (int nRow = 0; nRow < 4; nRow++)
            dm44Result.adElement[nColumn * 4 + nRow] = Row (nRow).Dot (dm44Other.Column (nColumn));
      }

      return dm44Result;
   }

   // A projective matrix leaves w other than 1, so the result is divided by it.
   DPOINT3 DMATRIX44::operator* (const DPOINT3& dp3Location) const
   {
      return (*this * dp3Location.Homogeneous ()).Cartesian ();
   }

   DVECTOR3 DMATRIX44::operator* (const DVECTOR3& dv3Direction) const
   {
      return (*this * dv3Direction.Homogeneous ()).Cartesian ();
   }

   DPOINT4 DMATRIX44::operator* (const DPOINT4& dp4Location) const
   {
      DPOINT4 dp4Result =
      {
         adElement[0] * dp4Location.dX + adElement[4] * dp4Location.dY + adElement[8]  * dp4Location.dZ + adElement[12] * dp4Location.dW,
         adElement[1] * dp4Location.dX + adElement[5] * dp4Location.dY + adElement[9]  * dp4Location.dZ + adElement[13] * dp4Location.dW,
         adElement[2] * dp4Location.dX + adElement[6] * dp4Location.dY + adElement[10] * dp4Location.dZ + adElement[14] * dp4Location.dW,
         adElement[3] * dp4Location.dX + adElement[7] * dp4Location.dY + adElement[11] * dp4Location.dZ + adElement[15] * dp4Location.dW,
      };

      return dp4Result;
   }

   DVECTOR4 DMATRIX44::operator* (const DVECTOR4& dv4Direction) const
   {
      DVECTOR4 dv4Result =
      {
         adElement[0] * dv4Direction.dX + adElement[4] * dv4Direction.dY + adElement[8]  * dv4Direction.dZ + adElement[12] * dv4Direction.dW,
         adElement[1] * dv4Direction.dX + adElement[5] * dv4Direction.dY + adElement[9]  * dv4Direction.dZ + adElement[13] * dv4Direction.dW,
         adElement[2] * dv4Direction.dX + adElement[6] * dv4Direction.dY + adElement[10] * dv4Direction.dZ + adElement[14] * dv4Direction.dW,
         adElement[3] * dv4Direction.dX + adElement[7] * dv4Direction.dY + adElement[11] * dv4Direction.dZ + adElement[15] * dv4Direction.dW,
      };

      return dv4Result;
   }

   DMATRIX44& DMATRIX44::operator*= (const DMATRIX44& dm44Other)
   {
      *this = *this * dm44Other;

      return *this;
   }

   double DMATRIX44::Element (int nRow, int nColumn) const
   {
      return adElement[nColumn * 4 + nRow];
   }

   void DMATRIX44::Element (int nRow, int nColumn, double dValue)
   {
      adElement[nColumn * 4 + nRow] = dValue;
   }

   DVECTOR4 DMATRIX44::Column (int nColumn) const
   {
      DVECTOR4 dv4Result = { adElement[nColumn * 4], adElement[nColumn * 4 + 1], adElement[nColumn * 4 + 2], adElement[nColumn * 4 + 3] };

      return dv4Result;
   }

   void DMATRIX44::Column (int nColumn, const DVECTOR4& dv4Column)
   {
      adElement[nColumn * 4]     = dv4Column.dX;
      adElement[nColumn * 4 + 1] = dv4Column.dY;
      adElement[nColumn * 4 + 2] = dv4Column.dZ;
      adElement[nColumn * 4 + 3] = dv4Column.dW;
   }

   DVECTOR4 DMATRIX44::Row (int nRow) const
   {
      DVECTOR4 dv4Result = { adElement[nRow], adElement[4 + nRow], adElement[8 + nRow], adElement[12 + nRow] };

      return dv4Result;
   }

   DMATRIX44 DMATRIX44::Transpose () const
   {
      DMATRIX44 dm44Result;

      for (int nColumn = 0; nColumn < 4; nColumn++)
         dm44Result.Column (nColumn, Row (nColumn));

      return dm44Result;
   }

   // Laplace expansion by 2x2 minors: dS* from the top two rows, dC* from the
   // bottom two.
   DMATRIX44 DMATRIX44::Inverse () const
   {
      DMATRIX44 dm44Result = { { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 } };

      double d00 = Element (0, 0);
      double d01 = Element (0, 1);
      double d02 = Element (0, 2);
      double d03 = Element (0, 3);
      double d10 = Element (1, 0);
      double d11 = Element (1, 1);
      double d12 = Element (1, 2);
      double d13 = Element (1, 3);
      double d20 = Element (2, 0);
      double d21 = Element (2, 1);
      double d22 = Element (2, 2);
      double d23 = Element (2, 3);
      double d30 = Element (3, 0);
      double d31 = Element (3, 1);
      double d32 = Element (3, 2);
      double d33 = Element (3, 3);

      double dS0 = d00 * d11 - d10 * d01;
      double dS1 = d00 * d12 - d10 * d02;
      double dS2 = d00 * d13 - d10 * d03;
      double dS3 = d01 * d12 - d11 * d02;
      double dS4 = d01 * d13 - d11 * d03;
      double dS5 = d02 * d13 - d12 * d03;

      double dC5 = d22 * d33 - d32 * d23;
      double dC4 = d21 * d33 - d31 * d23;
      double dC3 = d21 * d32 - d31 * d22;
      double dC2 = d20 * d33 - d30 * d23;
      double dC1 = d20 * d32 - d30 * d22;
      double dC0 = d20 * d31 - d30 * d21;

      double dDeterminant = dS0 * dC5 - dS1 * dC4 + dS2 * dC3 + dS3 * dC2 - dS4 * dC1 + dS5 * dC0;

      if (dDeterminant != 0.0)
      {
         double dScale = 1.0 / dDeterminant;

         dm44Result.Element (0, 0, ( d11 * dC5 - d12 * dC4 + d13 * dC3) * dScale);
         dm44Result.Element (0, 1, (-d01 * dC5 + d02 * dC4 - d03 * dC3) * dScale);
         dm44Result.Element (0, 2, ( d31 * dS5 - d32 * dS4 + d33 * dS3) * dScale);
         dm44Result.Element (0, 3, (-d21 * dS5 + d22 * dS4 - d23 * dS3) * dScale);

         dm44Result.Element (1, 0, (-d10 * dC5 + d12 * dC2 - d13 * dC1) * dScale);
         dm44Result.Element (1, 1, ( d00 * dC5 - d02 * dC2 + d03 * dC1) * dScale);
         dm44Result.Element (1, 2, (-d30 * dS5 + d32 * dS2 - d33 * dS1) * dScale);
         dm44Result.Element (1, 3, ( d20 * dS5 - d22 * dS2 + d23 * dS1) * dScale);

         dm44Result.Element (2, 0, ( d10 * dC4 - d11 * dC2 + d13 * dC0) * dScale);
         dm44Result.Element (2, 1, (-d00 * dC4 + d01 * dC2 - d03 * dC0) * dScale);
         dm44Result.Element (2, 2, ( d30 * dS4 - d31 * dS2 + d33 * dS0) * dScale);
         dm44Result.Element (2, 3, (-d20 * dS4 + d21 * dS2 - d23 * dS0) * dScale);

         dm44Result.Element (3, 0, (-d10 * dC3 + d11 * dC1 - d12 * dC0) * dScale);
         dm44Result.Element (3, 1, ( d00 * dC3 - d01 * dC1 + d02 * dC0) * dScale);
         dm44Result.Element (3, 2, (-d30 * dS3 + d31 * dS1 - d32 * dS0) * dScale);
         dm44Result.Element (3, 3, ( d20 * dS3 - d21 * dS1 + d22 * dS0) * dScale);
      }

      return dm44Result;
   }

   double DMATRIX44::Determinant () const
   {
      double dS0 = Element (0, 0) * Element (1, 1) - Element (1, 0) * Element (0, 1);
      double dS1 = Element (0, 0) * Element (1, 2) - Element (1, 0) * Element (0, 2);
      double dS2 = Element (0, 0) * Element (1, 3) - Element (1, 0) * Element (0, 3);
      double dS3 = Element (0, 1) * Element (1, 2) - Element (1, 1) * Element (0, 2);
      double dS4 = Element (0, 1) * Element (1, 3) - Element (1, 1) * Element (0, 3);
      double dS5 = Element (0, 2) * Element (1, 3) - Element (1, 2) * Element (0, 3);

      double dC5 = Element (2, 2) * Element (3, 3) - Element (3, 2) * Element (2, 3);
      double dC4 = Element (2, 1) * Element (3, 3) - Element (3, 1) * Element (2, 3);
      double dC3 = Element (2, 1) * Element (3, 2) - Element (3, 1) * Element (2, 2);
      double dC2 = Element (2, 0) * Element (3, 3) - Element (3, 0) * Element (2, 3);
      double dC1 = Element (2, 0) * Element (3, 2) - Element (3, 0) * Element (2, 2);
      double dC0 = Element (2, 0) * Element (3, 1) - Element (3, 0) * Element (2, 1);

      return dS0 * dC5 - dS1 * dC4 + dS2 * dC3 + dS3 * dC2 - dS4 * dC1 + dS5 * dC0;
   }

   // Assumes an affine matrix (bottom row 0, 0, 0, 1).
   void DMATRIX44::Decompose (DPOINT3& dp3Position, DQUAT4& dq4Rotation, DDIAGONAL3& dd3Scale) const
   {
      dp3Position = { adElement[12], adElement[13], adElement[14] };

      Cartesian ().Decompose (dq4Rotation, dd3Scale);
   }

   DMATRIX33 DMATRIX44::Cartesian () const
   {
      DMATRIX33 dm33Result;

      for (int nColumn = 0; nColumn < 3; nColumn++)
         dm33Result.Column (nColumn, Column (nColumn).Cartesian ());

      return dm33Result;
   }

   DMATRIX44 DMATRIX44::Identity ()
   {
      DMATRIX44 dm44Result = { { 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0 } };

      return dm44Result;
   }

   DMATRIX44 DMATRIX44::Translation (const DVECTOR3& dv3Offset)
   {
      DMATRIX44 dm44Result = Identity ();

      dm44Result.Column (3, DVECTOR4 { dv3Offset.dX, dv3Offset.dY, dv3Offset.dZ, 1.0 });

      return dm44Result;
   }

   DMATRIX44 DMATRIX44::Rotation (const DQUAT4& dq4Rotation)
   {
      return DMATRIX33::Rotation (dq4Rotation).Homogeneous ();
   }

   DMATRIX44 DMATRIX44::Scale (const DDIAGONAL3& dd3Scale)
   {
      return DMATRIX33::Scale (dd3Scale).Homogeneous ();
   }

   DMATRIX44 DMATRIX44::Compose (const DPOINT3& dp3Position, const DQUAT4& dq4Rotation, const DDIAGONAL3& dd3Scale)
   {
      DMATRIX44 dm44Result = DMATRIX33::Compose (dq4Rotation, dd3Scale).Homogeneous ();

      dm44Result.Column (3, DVECTOR4 { dp3Position.dX, dp3Position.dY, dp3Position.dZ, 1.0 });

      return dm44Result;
   }
}
