
#pragma once

#include <cfloat>

#if defined(__AVR__)
  #include <math.h>
#else
  #include <cmath>
#endif

namespace pankey{

	namespace Utility{

		namespace Math{

			class Matrix3f{
				public:
				
					float m00, m01, m02,
						m10, m11, m12,
						m20, m21, m22;
					const static Matrix3f ZERO;
					const static Matrix3f IDENTITY;


					Matrix3f(){
						this->loadIdentity();
					}
					
					Matrix3f(	float m00, float m01, float m02, 
								float m10, float m11, float m12, 
								float m20, float m21, float m22){
						this->m00 = m00;
						this->m01 = m01;
						this->m02 = m02;
						this->m10 = m10;
						this->m11 = m11;
						this->m12 = m12;
						this->m20 = m20;
						this->m21 = m21;
						this->m22 = m22;
					}
					
					Matrix3f(const Matrix3f& matrix){
						this->m00 = matrix.m00;
						this->m01 = matrix.m01;
						this->m02 = matrix.m02;
						this->m10 = matrix.m10;
						this->m11 = matrix.m11;
						this->m12 = matrix.m12;
						this->m20 = matrix.m20;
						this->m21 = matrix.m21;
						this->m22 = matrix.m22;
					}
					
					void absolute(){
						this->m00 = abs(this->m00);
						this->m01 = abs(this->m01);
						this->m02 = abs(this->m02);
						this->m10 = abs(this->m10);
						this->m11 = abs(this->m11);
						this->m12 = abs(this->m12);
						this->m20 = abs(this->m20);
						this->m21 = abs(this->m21);
						this->m22 = abs(this->m22);
					}
					
					void set(const Matrix3f& matrix){
						this->m00 = matrix.m00;
						this->m01 = matrix.m01;
						this->m02 = matrix.m02;
						this->m10 = matrix.m10;
						this->m11 = matrix.m11;
						this->m12 = matrix.m12;
						this->m20 = matrix.m20;
						this->m21 = matrix.m21;
						this->m22 = matrix.m22;
					}

					float get(int i, int j){
						switch (i) {
							case 0:
								switch (j) {
									case 0:
										return m00;
									case 1:
										return m01;
									case 2:
										return m02;
								}
							case 1:
								switch (j) {
									case 0:
										return m10;
									case 1:
										return m11;
									case 2:
										return m12;
								}
							case 2:
								switch (j) {
									case 0:
										return m20;
									case 1:
										return m21;
									case 2:
										return m22;
								}
						}
					}
					
					void normalize(){
						Matrix3f store;
						float mag = 1.0f / sqrt(
								m00 * m00
								+ m10 * m10
								+ m20 * m20);

						store.m00 = m00 * mag;
						store.m10 = m10 * mag;
						store.m20 = m20 * mag;

						mag = 1.0f / sqrt(
								m01 * m01
								+ m11 * m11
								+ m21 * m21);

						store.m01 = m01 * mag;
						store.m11 = m11 * mag;
						store.m21 = m21 * mag;

						store.m02 = store.m10 * store.m21 - store.m11 * store.m20;
						store.m12 = store.m01 * store.m20 - store.m00 * store.m21;
						store.m22 = store.m00 * store.m11 - store.m01 * store.m10;
						this->set(store);
					}
					
					Matrix3f set(int i, int j, float value){
						switch (i) {
							case 0:
								switch (j) {
									case 0:
										this->m00 = value;
										return *this;
									case 1:
										this->m01 = value;
										return *this;
									case 2:
										this->m02 = value;
										return *this;
								}
							case 1:
								switch (j) {
									case 0:
										this->m10 = value;
										return *this;
									case 1:
										this->m11 = value;
										return *this;
									case 2:
										this->m12 = value;
										return *this;
								}
							case 2:
								switch (j) {
									case 0:
										this->m20 = value;
										return *this;
									case 1:
										this->m21 = value;
										return *this;
									case 2:
										this->m22 = value;
										return *this;
								}
						}
					}
					
					void loadIdentity(){
						this->m01 = this->m02 = this->m10 = this->m12 = this->m20 = this->m21 = 0;
						this->m00 = this->m11 = this->m22 = 1;
					}
					
					bool isIdentity(){
						return (this->m00 == 1 && this->m01 == 0 && this->m02 == 0)
								&& (this->m10 == 0 && this->m11 == 1 && this->m12 == 0)
								&& (this->m20 == 0 && this->m21 == 0 && this->m22 == 1);
					}
					
					void mult(float scale){
						this->m00 *= scale;
						this->m01 *= scale;
						this->m02 *= scale;
						this->m10 *= scale;
						this->m11 *= scale;
						this->m12 *= scale;
						this->m20 *= scale;
						this->m21 *= scale;
						this->m22 *= scale;
					}
					
					void mult(const Matrix3f& mat){
						float temp00, temp01, temp02;
						float temp10, temp11, temp12;
						float temp20, temp21, temp22;
						
						temp00 = m00 * mat.m00 + m01 * mat.m10 + m02 * mat.m20;
						temp01 = m00 * mat.m01 + m01 * mat.m11 + m02 * mat.m21;
						temp02 = m00 * mat.m02 + m01 * mat.m12 + m02 * mat.m22;
						temp10 = m10 * mat.m00 + m11 * mat.m10 + m12 * mat.m20;
						temp11 = m10 * mat.m01 + m11 * mat.m11 + m12 * mat.m21;
						temp12 = m10 * mat.m02 + m11 * mat.m12 + m12 * mat.m22;
						temp20 = m20 * mat.m00 + m21 * mat.m10 + m22 * mat.m20;
						temp21 = m20 * mat.m01 + m21 * mat.m11 + m22 * mat.m21;
						temp22 = m20 * mat.m02 + m21 * mat.m12 + m22 * mat.m22;

						this->m00 = temp00;
						this->m01 = temp01;
						this->m02 = temp02;
						this->m10 = temp10;
						this->m11 = temp11;
						this->m12 = temp12;
						this->m20 = temp20;
						this->m21 = temp21;
						this->m22 = temp22;
					}
					
					Matrix3f transpose(){
						float tmp = m01;
						m01 = m10;
						m10 = tmp;

						tmp = m02;
						m02 = m20;
						m20 = tmp;

						tmp = m12;
						m12 = m21;
						m21 = tmp;
					}
					
					void invert(){
						float det = determinant();
						if (abs(det) <= 0.0f) {
							zero();
							return;
						}

						float f00 = m11 * m22 - m12 * m21;
						float f01 = m02 * m21 - m01 * m22;
						float f02 = m01 * m12 - m02 * m11;
						float f10 = m12 * m20 - m10 * m22;
						float f11 = m00 * m22 - m02 * m20;
						float f12 = m02 * m10 - m00 * m12;
						float f20 = m10 * m21 - m11 * m20;
						float f21 = m01 * m20 - m00 * m21;
						float f22 = m00 * m11 - m01 * m10;

						this->m00 = f00;
						this->m01 = f01;
						this->m02 = f02;
						this->m10 = f10;
						this->m11 = f11;
						this->m12 = f12;
						this->m20 = f20;
						this->m21 = f21;
						this->m22 = f22;

						this->mult(1.0f / det);
					}
					
					Matrix3f adjoint(){
						float nm00 = m11 * m22 - m12 * m21;
						float nm01 = m02 * m21 - m01 * m22;
						float nm02 = m01 * m12 - m02 * m11;
						float nm10 = m12 * m20 - m10 * m22;
						float nm11 = m00 * m22 - m02 * m20;
						float nm12 = m02 * m10 - m00 * m12;
						float nm20 = m10 * m21 - m11 * m20;
						float nm21 = m01 * m20 - m00 * m21;
						float nm22 = m00 * m11 - m01 * m10;

						return Matrix3f(nm00,nm01,nm02,nm10,nm11,nm12,nm20,nm21,nm22);
					}
					
					float determinant() const{
						float fCo00 = m11 * m22 - m12 * m21;
						float fCo10 = m12 * m20 - m10 * m22;
						float fCo20 = m10 * m21 - m11 * m20;
						float fDet = m00 * fCo00 + m01 * fCo10 + m02 * fCo20;
						return fDet;
					}
					
					void zero(){
						m00 = m01 = m02 = m10 = m11 = m12 = m20 = m21 = m22 = 0.0f;
					}
					
					// Matrix3f transpose(){
					// 	float tm00 = this->m00;
					// 	float tm01 = this->m01;
					// 	float tm02 = this->m02;
					// 	float tm10 = this->m10;
					// 	float tm11 = this->m11;
					// 	float tm12 = this->m12;
					// 	float tm20 = this->m20;
					// 	float tm21 = this->m21;
					// 	float tm22 = this->m22;
						
					// 	float tmp = tm01;
					// 	tm01 = tm10;
					// 	tm10 = tmp;

					// 	tmp = tm02;
					// 	tm02 = tm20;
					// 	tm20 = tmp;

					// 	tmp = tm12;
					// 	tm12 = tm21;
					// 	tm21 = tmp;

					// 	return Matrix3f(tm00, tm01, tm02, 
					// 					tm10, tm11, tm12, 
					// 					tm20, tm21, tm22);
					// }
					
					Matrix3f transposeNew(){
						return Matrix3f(this->m00, this->m10, this->m20, this->m01, this->m11, this->m21, this->m02, this->m12, this->m22);
					}
					
					static bool equalIdentity(const Matrix3f& mat){
						if (abs(mat.m00 - 1) > 1e-4) {
							return false;
						}
						if (abs(mat.m11 - 1) > 1e-4) {
							return false;
						}
						if (abs(mat.m22 - 1) > 1e-4) {
							return false;
						}

						if (abs(mat.m01) > 1e-4) {
							return false;
						}
						if (abs(mat.m02) > 1e-4) {
							return false;
						}

						if (abs(mat.m10) > 1e-4) {
							return false;
						}
						if (abs(mat.m12) > 1e-4) {
							return false;
						}

						if (abs(mat.m20) > 1e-4) {
							return false;
						}
						if (abs(mat.m21) > 1e-4) {
							return false;
						}

						return true;
					}
					
					Matrix3f operator=(const Matrix3f& a){
						this->m00 = a.m00;
						this->m01 = a.m01;
						this->m02 = a.m02;
						this->m10 = a.m10;
						this->m11 = a.m11;
						this->m12 = a.m12;
						this->m20 = a.m20;
						this->m21 = a.m21;
						this->m22 = a.m22;
						return Matrix3f(this->m00, this->m01, this->m02, 
										this->m10, this->m11, this->m12, 
										this->m20, this->m21, this->m22);
					}

					Matrix3f operator=(const float a[9]){
						this->m00 = a[0];
						this->m01 = a[1];
						this->m02 = a[2];
						this->m10 = a[3];
						this->m11 = a[4];
						this->m12 = a[5];
						this->m20 = a[6];
						this->m21 = a[7];
						this->m22 = a[8];
						return Matrix3f(this->m00, this->m01, this->m02, 
										this->m10, this->m11, this->m12, 
										this->m20, this->m21, this->m22);
					}
					bool operator==(const Matrix3f& a){
						if (this->m00 != a.m00) {
							return false;
						}
						if (this->m01 != a.m01) {
							return false;
						}
						if (this->m02 != a.m02) {
							return false;
						}

						if (this->m10 != a.m10) {
							return false;
						}
						if (this->m11 != a.m11) {
							return false;
						}
						if (this->m12 != a.m12) {
							return false;
						}

						if (this->m20 != a.m20) {
							return false;
						}
						if (this->m21 != a.m21) {
							return false;
						}
						if (this->m22 != a.m22) {
							return false;
						}

						return true;
					}
					bool operator!=(const Matrix3f& a){
						if (this->m00 == a.m00) {
							return false;
						}
						if (this->m01 == a.m01) {
							return false;
						}
						if (this->m02 == a.m02) {
							return false;
						}

						if (this->m10 == a.m10) {
							return false;
						}
						if (this->m11 == a.m11) {
							return false;
						}
						if (this->m12 == a.m12) {
							return false;
						}

						if (this->m20 == a.m20) {
							return false;
						}
						if (this->m21 == a.m21) {
							return false;
						}
						if (this->m22 == a.m22) {
							return false;
						}

						return true;
					}
					
					Matrix3f operator*(const Matrix3f& mat){
						float temp00, temp01, temp02;
						float temp10, temp11, temp12;
						float temp20, temp21, temp22;

						Matrix3f product;
						
						temp00 = this->m00 * mat.m00 + this->m01 * mat.m10 + this->m02 * mat.m20;
						temp01 = this->m00 * mat.m01 + this->m01 * mat.m11 + this->m02 * mat.m21;
						temp02 = this->m00 * mat.m02 + this->m01 * mat.m12 + this->m02 * mat.m22;
						temp10 = this->m10 * mat.m00 + this->m11 * mat.m10 + this->m12 * mat.m20;
						temp11 = this->m10 * mat.m01 + this->m11 * mat.m11 + this->m12 * mat.m21;
						temp12 = this->m10 * mat.m02 + this->m11 * mat.m12 + this->m12 * mat.m22;
						temp20 = this->m20 * mat.m00 + this->m21 * mat.m10 + this->m22 * mat.m20;
						temp21 = this->m20 * mat.m01 + this->m21 * mat.m11 + this->m22 * mat.m21;
						temp22 = this->m20 * mat.m02 + this->m21 * mat.m12 + this->m22 * mat.m22;

						product.m00 = temp00;
						product.m01 = temp01;
						product.m02 = temp02;
						product.m10 = temp10;
						product.m11 = temp11;
						product.m12 = temp12;
						product.m20 = temp20;
						product.m21 = temp21;
						product.m22 = temp22;

						return Matrix3f(product.m00, product.m01, product.m02, 
										product.m10, product.m11, product.m12, 
										product.m20, product.m21, product.m22);
					}
					Matrix3f operator*(const float a[9]){
						float temp00, temp01, temp02;
						float temp10, temp11, temp12;
						float temp20, temp21, temp22;

						Matrix3f product;
						Matrix3f mat;
						mat.m00 = a[0];
						mat.m01 = a[1];
						mat.m02 = a[2];
						mat.m10 = a[3];
						mat.m11 = a[4];
						mat.m12 = a[5];
						mat.m20 = a[6];
						mat.m21 = a[7];
						mat.m22 = a[8];
						
						temp00 = this->m00 * mat.m00 + this->m01 * mat.m10 + this->m02 * mat.m20;
						temp01 = this->m00 * mat.m01 + this->m01 * mat.m11 + this->m02 * mat.m21;
						temp02 = this->m00 * mat.m02 + this->m01 * mat.m12 + this->m02 * mat.m22;
						temp10 = this->m10 * mat.m00 + this->m11 * mat.m10 + this->m12 * mat.m20;
						temp11 = this->m10 * mat.m01 + this->m11 * mat.m11 + this->m12 * mat.m21;
						temp12 = this->m10 * mat.m02 + this->m11 * mat.m12 + this->m12 * mat.m22;
						temp20 = this->m20 * mat.m00 + this->m21 * mat.m10 + this->m22 * mat.m20;
						temp21 = this->m20 * mat.m01 + this->m21 * mat.m11 + this->m22 * mat.m21;
						temp22 = this->m20 * mat.m02 + this->m21 * mat.m12 + this->m22 * mat.m22;

						product.m00 = temp00;
						product.m01 = temp01;
						product.m02 = temp02;
						product.m10 = temp10;
						product.m11 = temp11;
						product.m12 = temp12;
						product.m20 = temp20;
						product.m21 = temp21;
						product.m22 = temp22;

						return Matrix3f(product.m00, product.m01, product.m02, 
										product.m10, product.m11, product.m12, 
										product.m20, product.m21, product.m22);
					}
					
					Matrix3f operator*=(const Matrix3f& mat){
						float temp00, temp01, temp02;
						float temp10, temp11, temp12;
						float temp20, temp21, temp22;
						
						temp00 = m00 * mat.m00 + m01 * mat.m10 + m02 * mat.m20;
						temp01 = m00 * mat.m01 + m01 * mat.m11 + m02 * mat.m21;
						temp02 = m00 * mat.m02 + m01 * mat.m12 + m02 * mat.m22;
						temp10 = m10 * mat.m00 + m11 * mat.m10 + m12 * mat.m20;
						temp11 = m10 * mat.m01 + m11 * mat.m11 + m12 * mat.m21;
						temp12 = m10 * mat.m02 + m11 * mat.m12 + m12 * mat.m22;
						temp20 = m20 * mat.m00 + m21 * mat.m10 + m22 * mat.m20;
						temp21 = m20 * mat.m01 + m21 * mat.m11 + m22 * mat.m21;
						temp22 = m20 * mat.m02 + m21 * mat.m12 + m22 * mat.m22;

						this->m00 = temp00;
						this->m01 = temp01;
						this->m02 = temp02;
						this->m10 = temp10;
						this->m11 = temp11;
						this->m12 = temp12;
						this->m20 = temp20;
						this->m21 = temp21;
						this->m22 = temp22;

						return Matrix3f(this->m00, this->m01, this->m02, 
										this->m10, this->m11, this->m12, 
										this->m20, this->m21, this->m22);
					}
					Matrix3f operator*=(const float a[9]){
						float temp00, temp01, temp02;
						float temp10, temp11, temp12;
						float temp20, temp21, temp22;
						
						Matrix3f mat;
						mat.m00 = a[0];
						mat.m01 = a[1];
						mat.m02 = a[2];
						mat.m10 = a[3];
						mat.m11 = a[4];
						mat.m12 = a[5];
						mat.m20 = a[6];
						mat.m21 = a[7];
						mat.m22 = a[8];
						
						temp00 = m00 * mat.m00 + m01 * mat.m10 + m02 * mat.m20;
						temp01 = m00 * mat.m01 + m01 * mat.m11 + m02 * mat.m21;
						temp02 = m00 * mat.m02 + m01 * mat.m12 + m02 * mat.m22;
						temp10 = m10 * mat.m00 + m11 * mat.m10 + m12 * mat.m20;
						temp11 = m10 * mat.m01 + m11 * mat.m11 + m12 * mat.m21;
						temp12 = m10 * mat.m02 + m11 * mat.m12 + m12 * mat.m22;
						temp20 = m20 * mat.m00 + m21 * mat.m10 + m22 * mat.m20;
						temp21 = m20 * mat.m01 + m21 * mat.m11 + m22 * mat.m21;
						temp22 = m20 * mat.m02 + m21 * mat.m12 + m22 * mat.m22;

						this->m00 = temp00;
						this->m01 = temp01;
						this->m02 = temp02;
						this->m10 = temp10;
						this->m11 = temp11;
						this->m12 = temp12;
						this->m20 = temp20;
						this->m21 = temp21;
						this->m22 = temp22;

						return Matrix3f(this->m00, this->m01, this->m02, 
										this->m10, this->m11, this->m12, 
										this->m20, this->m21, this->m22);
					}
					
					class MRow{
						friend class Matrix3f;
						public:
							float& operator[](int y){
								if(x == 0 && y == 0){
									return parent.m00;
								}else if(x == 0 && y == 1){
									return parent.m01;
								}else if(x == 0 && y == 2){
									return parent.m02;
								}else if(x == 1 && y == 0){
									return parent.m10;
								}else if(x == 1 && y == 1){
									return parent.m11;
								}else if(x == 1 && y == 2){
									return parent.m12;
								}else if(x == 2 && y == 0){
									return parent.m20;
								}else if(x == 2 && y == 1){
									return parent.m21;
								}else if(x == 2 && y == 2){
									return parent.m22;
								}
								return parent.m00;
							}
						private:
							MRow(Matrix3f &parent_, int row_) : parent(parent_),x(row_){}

							Matrix3f& parent;
							int x;
					};
					
					MRow operator[](int row){
						return MRow(*this, row);
					}
			};

			const Matrix3f Matrix3f::ZERO = Matrix3f(0, 0, 0, 0, 0, 0, 0, 0, 0);
			const Matrix3f Matrix3f::IDENTITY = Matrix3f();

		}

	}

}