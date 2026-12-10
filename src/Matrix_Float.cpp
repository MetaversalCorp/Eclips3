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
   **                                                         FMATRIX33                                                        **
   ****************************************************************************************************************************/

   FMATRIX33 FMATRIX33::operator* (const FMATRIX33& fm33Other) const
   {
      FMATRIX33 fm33Result;

      for (int nColumn = 0; nColumn < 3; nColumn++)
      {
         for (int nRow = 0; nRow < 3; nRow++)
            fm33Result.afElement[nColumn * 3 + nRow] = Row (nRow).Dot (fm33Other.Column (nColumn));
      }

      return fm33Result;
   }

   FVECTOR3 FMATRIX33::operator* (const FVECTOR3& fv3Direction) const
   {
      FVECTOR3 fv3Result =
      {
         afElement[0] * fv3Direction.fX + afElement[3] * fv3Direction.fY + afElement[6] * fv3Direction.fZ,
         afElement[1] * fv3Direction.fX + afElement[4] * fv3Direction.fY + afElement[7] * fv3Direction.fZ,
         afElement[2] * fv3Direction.fX + afElement[5] * fv3Direction.fY + afElement[8] * fv3Direction.fZ,
      };

      return fv3Result;
   }

   FPOINT3 FMATRIX33::operator* (const FPOINT3& fp3Location) const
   {
      return (*this * fp3Location.Vector ()).Point ();
   }

   FMATRIX33& FMATRIX33::operator*= (const FMATRIX33& fm33Other)
   {
      *this = *this * fm33Other;

      return *this;
   }

   float FMATRIX33::Element (int nRow, int nColumn) const
   {
      return afElement[nColumn * 3 + nRow];
   }

   void FMATRIX33::Element (int nRow, int nColumn, float fValue)
   {
      afElement[nColumn * 3 + nRow] = fValue;
   }

   FVECTOR3 FMATRIX33::Column (int nColumn) const
   {
      FVECTOR3 fv3Result = { afElement[nColumn * 3], afElement[nColumn * 3 + 1], afElement[nColumn * 3 + 2] };

      return fv3Result;
   }

   void FMATRIX33::Column (int nColumn, const FVECTOR3& fv3Column)
   {
      afElement[nColumn * 3]     = fv3Column.fX;
      afElement[nColumn * 3 + 1] = fv3Column.fY;
      afElement[nColumn * 3 + 2] = fv3Column.fZ;
   }

   FVECTOR3 FMATRIX33::Row (int nRow) const
   {
      FVECTOR3 fv3Result = { afElement[nRow], afElement[3 + nRow], afElement[6 + nRow] };

      return fv3Result;
   }

   FMATRIX33 FMATRIX33::Transpose () const
   {
      FMATRIX33 fm33Result;

      for (int nColumn = 0; nColumn < 3; nColumn++)
         fm33Result.Column (nColumn, Row (nColumn));

      return fm33Result;
   }

   // The rows of the inverse are the cross products of column pairs, over the
   // determinant.
   FMATRIX33 FMATRIX33::Inverse () const
   {
      FMATRIX33 fm33Result   = { { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
      FVECTOR3  fv3Column0   = Column (0);
      FVECTOR3  fv3Column1   = Column (1);
      FVECTOR3  fv3Column2   = Column (2);
      float     fDeterminant = fv3Column0.Dot (fv3Column1.Cross (fv3Column2));

      if (fDeterminant != 0.0f)
      {
         fm33Result = Basis (fv3Column1.Cross (fv3Column2) / fDeterminant, fv3Column2.Cross (fv3Column0) / fDeterminant, fv3Column0.Cross (fv3Column1) / fDeterminant).Transpose ();
      }

      return fm33Result;
   }

   float FMATRIX33::Determinant () const
   {
      return Column (0).Dot (Column (1).Cross (Column (2)));
   }

   float FMATRIX33::Trace () const
   {
      return afElement[0] + afElement[4] + afElement[8];
   }

   // Scale is each column's length, rotation the columns made unit. A column of
   // zero length is rebuilt from the other two, so a flattened axis still turns
   // with the rest.
   void FMATRIX33::Decompose (FQUAT4& fq4Rotation, FDIAGONAL3& fd3Scale) const
   {
      FVECTOR3 fv3X = Column (0);
      FVECTOR3 fv3Y = Column (1);
      FVECTOR3 fv3Z = Column (2);

      fd3Scale = { fv3X.Length (), fv3Y.Length (), fv3Z.Length () };

      if (Determinant () < 0.0f)
         fd3Scale.fX = -fd3Scale.fX;

      if (fd3Scale.fX != 0.0f)
         fv3X /= fd3Scale.fX;
      if (fd3Scale.fY != 0.0f)
         fv3Y /= fd3Scale.fY;
      if (fd3Scale.fZ != 0.0f)
         fv3Z /= fd3Scale.fZ;

      if (fd3Scale.fX == 0.0f)
         fv3X = fv3Y.Cross (fv3Z).Unit ();
      if (fd3Scale.fY == 0.0f)
         fv3Y = fv3Z.Cross (fv3X).Unit ();
      if (fd3Scale.fZ == 0.0f)
         fv3Z = fv3X.Cross (fv3Y).Unit ();

      float f00    = fv3X.fX;
      float f10    = fv3X.fY;
      float f20    = fv3X.fZ;
      float f01    = fv3Y.fX;
      float f11    = fv3Y.fY;
      float f21    = fv3Y.fZ;
      float f02    = fv3Z.fX;
      float f12    = fv3Z.fY;
      float f22    = fv3Z.fZ;
      float fTrace = f00 + f11 + f22;
      float fS;

      if (fTrace > 0.0f)
      {
         fS = 0.5f / std::sqrt (fTrace + 1.0f);
         fq4Rotation = { (f21 - f12) * fS, (f02 - f20) * fS, (f10 - f01) * fS, 0.25f / fS };
      }
      else if (f00 > f11  &&  f00 > f22)
      {
         fS = 2.0f * std::sqrt (1.0f + f00 - f11 - f22);
         fq4Rotation = { 0.25f * fS, (f01 + f10) / fS, (f02 + f20) / fS, (f21 - f12) / fS };
      }
      else if (f11 > f22)
      {
         fS = 2.0f * std::sqrt (1.0f + f11 - f00 - f22);
         fq4Rotation = { (f01 + f10) / fS, 0.25f * fS, (f12 + f21) / fS, (f02 - f20) / fS };
      }
      else
      {
         fS = 2.0f * std::sqrt (1.0f + f22 - f00 - f11);
         fq4Rotation = { (f02 + f20) / fS, (f12 + f21) / fS, 0.25f * fS, (f10 - f01) / fS };
      }

      fq4Rotation = fq4Rotation.Unit ();
   }

   FMATRIX44 FMATRIX33::Homogeneous () const
   {
      FMATRIX44 fm44Result = FMATRIX44::Identity ();

      for (int nColumn = 0; nColumn < 3; nColumn++)
         fm44Result.Column (nColumn, Column (nColumn).Homogeneous ());

      return fm44Result;
   }

   FMATRIX33 FMATRIX33::Identity ()
   {
      FMATRIX33 fm33Result = { { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f } };

      return fm33Result;
   }

   FMATRIX33 FMATRIX33::Rotation (const FQUAT4& fq4Rotation)
   {
      float fXX = 2.0f * fq4Rotation.fX * fq4Rotation.fX;
      float fXY = 2.0f * fq4Rotation.fX * fq4Rotation.fY;
      float fXZ = 2.0f * fq4Rotation.fX * fq4Rotation.fZ;
      float fXW = 2.0f * fq4Rotation.fX * fq4Rotation.fW;
      float fYY = 2.0f * fq4Rotation.fY * fq4Rotation.fY;
      float fYZ = 2.0f * fq4Rotation.fY * fq4Rotation.fZ;
      float fYW = 2.0f * fq4Rotation.fY * fq4Rotation.fW;
      float fZZ = 2.0f * fq4Rotation.fZ * fq4Rotation.fZ;
      float fZW = 2.0f * fq4Rotation.fZ * fq4Rotation.fW;

      // Each line is a column.
      FMATRIX33 fm33Result =
      {
         {
            1.0f - fYY - fZZ, fXY + fZW,       fXZ - fYW,
            fXY - fZW,       1.0f - fXX - fZZ, fYZ + fXW,
            fXZ + fYW,       fYZ - fXW,       1.0f - fXX - fYY,
         }
      };

      return fm33Result;
   }

   FMATRIX33 FMATRIX33::Scale (const FDIAGONAL3& fd3Scale)
   {
      FMATRIX33 fm33Result = { { fd3Scale.fX, 0.0f, 0.0f, 0.0f, fd3Scale.fY, 0.0f, 0.0f, 0.0f, fd3Scale.fZ } };

      return fm33Result;
   }

   FMATRIX33 FMATRIX33::Compose (const FQUAT4& fq4Rotation, const FDIAGONAL3& fd3Scale)
   {
      FMATRIX33 fm33Result = Rotation (fq4Rotation);

      fm33Result.Column (0, fm33Result.Column (0) * fd3Scale.fX);
      fm33Result.Column (1, fm33Result.Column (1) * fd3Scale.fY);
      fm33Result.Column (2, fm33Result.Column (2) * fd3Scale.fZ);

      return fm33Result;
   }

   FMATRIX33 FMATRIX33::Basis (const FVECTOR3& fv3AxisX, const FVECTOR3& fv3AxisY, const FVECTOR3& fv3AxisZ)
   {
      FMATRIX33 fm33Result;

      fm33Result.Column (0, fv3AxisX);
      fm33Result.Column (1, fv3AxisY);
      fm33Result.Column (2, fv3AxisZ);

      return fm33Result;
   }

   /****************************************************************************************************************************
   **                                                        FMATRIX44                                                        **
   ****************************************************************************************************************************/

   FMATRIX44 FMATRIX44::operator* (const FMATRIX44& fm44Other) const
   {
      FMATRIX44 fm44Result;

      for (int nColumn = 0; nColumn < 4; nColumn++)
      {
         for (int nRow = 0; nRow < 4; nRow++)
            fm44Result.afElement[nColumn * 4 + nRow] = Row (nRow).Dot (fm44Other.Column (nColumn));
      }

      return fm44Result;
   }

   // A projective matrix leaves w other than 1, so the result is divided by it.
   FPOINT3 FMATRIX44::operator* (const FPOINT3& fp3Location) const
   {
      return (*this * fp3Location.Homogeneous ()).Cartesian ();
   }

   FVECTOR3 FMATRIX44::operator* (const FVECTOR3& fv3Direction) const
   {
      return (*this * fv3Direction.Homogeneous ()).Cartesian ();
   }

   FPOINT4 FMATRIX44::operator* (const FPOINT4& fp4Location) const
   {
      FPOINT4 fp4Result =
      {
         afElement[0] * fp4Location.fX + afElement[4] * fp4Location.fY + afElement[8]  * fp4Location.fZ + afElement[12] * fp4Location.fW,
         afElement[1] * fp4Location.fX + afElement[5] * fp4Location.fY + afElement[9]  * fp4Location.fZ + afElement[13] * fp4Location.fW,
         afElement[2] * fp4Location.fX + afElement[6] * fp4Location.fY + afElement[10] * fp4Location.fZ + afElement[14] * fp4Location.fW,
         afElement[3] * fp4Location.fX + afElement[7] * fp4Location.fY + afElement[11] * fp4Location.fZ + afElement[15] * fp4Location.fW,
      };

      return fp4Result;
   }

   FVECTOR4 FMATRIX44::operator* (const FVECTOR4& fv4Direction) const
   {
      FVECTOR4 fv4Result =
      {
         afElement[0] * fv4Direction.fX + afElement[4] * fv4Direction.fY + afElement[8]  * fv4Direction.fZ + afElement[12] * fv4Direction.fW,
         afElement[1] * fv4Direction.fX + afElement[5] * fv4Direction.fY + afElement[9]  * fv4Direction.fZ + afElement[13] * fv4Direction.fW,
         afElement[2] * fv4Direction.fX + afElement[6] * fv4Direction.fY + afElement[10] * fv4Direction.fZ + afElement[14] * fv4Direction.fW,
         afElement[3] * fv4Direction.fX + afElement[7] * fv4Direction.fY + afElement[11] * fv4Direction.fZ + afElement[15] * fv4Direction.fW,
      };

      return fv4Result;
   }

   FMATRIX44& FMATRIX44::operator*= (const FMATRIX44& fm44Other)
   {
      *this = *this * fm44Other;

      return *this;
   }

   float FMATRIX44::Element (int nRow, int nColumn) const
   {
      return afElement[nColumn * 4 + nRow];
   }

   void FMATRIX44::Element (int nRow, int nColumn, float fValue)
   {
      afElement[nColumn * 4 + nRow] = fValue;
   }

   FVECTOR4 FMATRIX44::Column (int nColumn) const
   {
      FVECTOR4 fv4Result = { afElement[nColumn * 4], afElement[nColumn * 4 + 1], afElement[nColumn * 4 + 2], afElement[nColumn * 4 + 3] };

      return fv4Result;
   }

   void FMATRIX44::Column (int nColumn, const FVECTOR4& fv4Column)
   {
      afElement[nColumn * 4]     = fv4Column.fX;
      afElement[nColumn * 4 + 1] = fv4Column.fY;
      afElement[nColumn * 4 + 2] = fv4Column.fZ;
      afElement[nColumn * 4 + 3] = fv4Column.fW;
   }

   FVECTOR4 FMATRIX44::Row (int nRow) const
   {
      FVECTOR4 fv4Result = { afElement[nRow], afElement[4 + nRow], afElement[8 + nRow], afElement[12 + nRow] };

      return fv4Result;
   }

   FMATRIX44 FMATRIX44::Transpose () const
   {
      FMATRIX44 fm44Result;

      for (int nColumn = 0; nColumn < 4; nColumn++)
         fm44Result.Column (nColumn, Row (nColumn));

      return fm44Result;
   }

   // Laplace expansion by 2x2 minors: fS* from the top two rows, fC* from the
   // bottom two.
   FMATRIX44 FMATRIX44::Inverse () const
   {
      FMATRIX44 fm44Result = { { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

      float f00 = Element (0, 0);
      float f01 = Element (0, 1);
      float f02 = Element (0, 2);
      float f03 = Element (0, 3);
      float f10 = Element (1, 0);
      float f11 = Element (1, 1);
      float f12 = Element (1, 2);
      float f13 = Element (1, 3);
      float f20 = Element (2, 0);
      float f21 = Element (2, 1);
      float f22 = Element (2, 2);
      float f23 = Element (2, 3);
      float f30 = Element (3, 0);
      float f31 = Element (3, 1);
      float f32 = Element (3, 2);
      float f33 = Element (3, 3);

      float fS0 = f00 * f11 - f10 * f01;
      float fS1 = f00 * f12 - f10 * f02;
      float fS2 = f00 * f13 - f10 * f03;
      float fS3 = f01 * f12 - f11 * f02;
      float fS4 = f01 * f13 - f11 * f03;
      float fS5 = f02 * f13 - f12 * f03;

      float fC5 = f22 * f33 - f32 * f23;
      float fC4 = f21 * f33 - f31 * f23;
      float fC3 = f21 * f32 - f31 * f22;
      float fC2 = f20 * f33 - f30 * f23;
      float fC1 = f20 * f32 - f30 * f22;
      float fC0 = f20 * f31 - f30 * f21;

      float fDeterminant = fS0 * fC5 - fS1 * fC4 + fS2 * fC3 + fS3 * fC2 - fS4 * fC1 + fS5 * fC0;

      if (fDeterminant != 0.0f)
      {
         float fScale = 1.0f / fDeterminant;

         fm44Result.Element (0, 0, ( f11 * fC5 - f12 * fC4 + f13 * fC3) * fScale);
         fm44Result.Element (0, 1, (-f01 * fC5 + f02 * fC4 - f03 * fC3) * fScale);
         fm44Result.Element (0, 2, ( f31 * fS5 - f32 * fS4 + f33 * fS3) * fScale);
         fm44Result.Element (0, 3, (-f21 * fS5 + f22 * fS4 - f23 * fS3) * fScale);

         fm44Result.Element (1, 0, (-f10 * fC5 + f12 * fC2 - f13 * fC1) * fScale);
         fm44Result.Element (1, 1, ( f00 * fC5 - f02 * fC2 + f03 * fC1) * fScale);
         fm44Result.Element (1, 2, (-f30 * fS5 + f32 * fS2 - f33 * fS1) * fScale);
         fm44Result.Element (1, 3, ( f20 * fS5 - f22 * fS2 + f23 * fS1) * fScale);

         fm44Result.Element (2, 0, ( f10 * fC4 - f11 * fC2 + f13 * fC0) * fScale);
         fm44Result.Element (2, 1, (-f00 * fC4 + f01 * fC2 - f03 * fC0) * fScale);
         fm44Result.Element (2, 2, ( f30 * fS4 - f31 * fS2 + f33 * fS0) * fScale);
         fm44Result.Element (2, 3, (-f20 * fS4 + f21 * fS2 - f23 * fS0) * fScale);

         fm44Result.Element (3, 0, (-f10 * fC3 + f11 * fC1 - f12 * fC0) * fScale);
         fm44Result.Element (3, 1, ( f00 * fC3 - f01 * fC1 + f02 * fC0) * fScale);
         fm44Result.Element (3, 2, (-f30 * fS3 + f31 * fS1 - f32 * fS0) * fScale);
         fm44Result.Element (3, 3, ( f20 * fS3 - f21 * fS1 + f22 * fS0) * fScale);
      }

      return fm44Result;
   }

   float FMATRIX44::Determinant () const
   {
      float fS0 = Element (0, 0) * Element (1, 1) - Element (1, 0) * Element (0, 1);
      float fS1 = Element (0, 0) * Element (1, 2) - Element (1, 0) * Element (0, 2);
      float fS2 = Element (0, 0) * Element (1, 3) - Element (1, 0) * Element (0, 3);
      float fS3 = Element (0, 1) * Element (1, 2) - Element (1, 1) * Element (0, 2);
      float fS4 = Element (0, 1) * Element (1, 3) - Element (1, 1) * Element (0, 3);
      float fS5 = Element (0, 2) * Element (1, 3) - Element (1, 2) * Element (0, 3);

      float fC5 = Element (2, 2) * Element (3, 3) - Element (3, 2) * Element (2, 3);
      float fC4 = Element (2, 1) * Element (3, 3) - Element (3, 1) * Element (2, 3);
      float fC3 = Element (2, 1) * Element (3, 2) - Element (3, 1) * Element (2, 2);
      float fC2 = Element (2, 0) * Element (3, 3) - Element (3, 0) * Element (2, 3);
      float fC1 = Element (2, 0) * Element (3, 2) - Element (3, 0) * Element (2, 2);
      float fC0 = Element (2, 0) * Element (3, 1) - Element (3, 0) * Element (2, 1);

      return fS0 * fC5 - fS1 * fC4 + fS2 * fC3 + fS3 * fC2 - fS4 * fC1 + fS5 * fC0;
   }

   // Assumes an affine matrix (bottom row 0, 0, 0, 1).
   void FMATRIX44::Decompose (FPOINT3& fp3Position, FQUAT4& fq4Rotation, FDIAGONAL3& fd3Scale) const
   {
      fp3Position = { afElement[12], afElement[13], afElement[14] };

      Cartesian ().Decompose (fq4Rotation, fd3Scale);
   }

   FMATRIX33 FMATRIX44::Cartesian () const
   {
      FMATRIX33 fm33Result;

      for (int nColumn = 0; nColumn < 3; nColumn++)
         fm33Result.Column (nColumn, Column (nColumn).Cartesian ());

      return fm33Result;
   }

   FMATRIX44 FMATRIX44::Identity ()
   {
      FMATRIX44 fm44Result = { { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f } };

      return fm44Result;
   }

   FMATRIX44 FMATRIX44::Translation (const FVECTOR3& fv3Offset)
   {
      FMATRIX44 fm44Result = Identity ();

      fm44Result.Column (3, FVECTOR4 { fv3Offset.fX, fv3Offset.fY, fv3Offset.fZ, 1.0f });

      return fm44Result;
   }

   FMATRIX44 FMATRIX44::Rotation (const FQUAT4& fq4Rotation)
   {
      return FMATRIX33::Rotation (fq4Rotation).Homogeneous ();
   }

   FMATRIX44 FMATRIX44::Scale (const FDIAGONAL3& fd3Scale)
   {
      return FMATRIX33::Scale (fd3Scale).Homogeneous ();
   }

   FMATRIX44 FMATRIX44::Compose (const FPOINT3& fp3Position, const FQUAT4& fq4Rotation, const FDIAGONAL3& fd3Scale)
   {
      FMATRIX44 fm44Result = FMATRIX33::Compose (fq4Rotation, fd3Scale).Homogeneous ();

      fm44Result.Column (3, FVECTOR4 { fp3Position.fX, fp3Position.fY, fp3Position.fZ, 1.0f });

      return fm44Result;
   }
}
