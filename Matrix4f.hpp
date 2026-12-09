
#pragma once

#if defined(__AVR__)
  #include <math.h>
#else
  #include <cmath>
#endif

namespace pankey{

	namespace Utility{

		namespace Math{

			class Matrix4f{
				public:

					float m00, m01, m02, m03;
					float m10, m11, m12, m13;
					float m20, m21, m22, m23;
					float m30, m31, m32, m33;
					const static Matrix4f ZERO;
					const static Matrix4f IDENTITY;
					
					Matrix4f(){
						this->loadIdentity();
					}
					Matrix4f(float m00, float m01, float m02, float m03,
							float m10, float m11, float m12, float m13,
							float m20, float m21, float m22, float m23,
							float m30, float m31, float m32, float m33){

						this->m00 = m00;
						this->m01 = m01;
						this->m02 = m02;
						this->m03 = m03;
						this->m10 = m10;
						this->m11 = m11;
						this->m12 = m12;
						this->m13 = m13;
						this->m20 = m20;
						this->m21 = m21;
						this->m22 = m22;
						this->m23 = m23;
						this->m30 = m30;
						this->m31 = m31;
						this->m32 = m32;
						this->m33 = m33;
					}
					
					float get(int i, int j) const{
						switch (i) {
							case 0:
								switch (j) {
									case 0:
										return m00;
									case 1:
										return m01;
									case 2:
										return m02;
									case 3:
										return m03;
								}
							case 1:
								switch (j) {
									case 0:
										return m10;
									case 1:
										return m11;
									case 2:
										return m12;
									case 3:
										return m13;
								}
							case 2:
								switch (j) {
									case 0:
										return m20;
									case 1:
										return m21;
									case 2:
										return m22;
									case 3:
										return m23;
								}
							case 3:
								switch (j) {
									case 0:
										return m30;
									case 1:
										return m31;
									case 2:
										return m32;
									case 3:
										return m33;
								}
						}
						return 0.0f;
					}
					
					void set(int i, int j, float value){
						switch (i) {
							case 0:
								switch (j) {
									case 0:
										this->m00 = value;
									case 1:
										this->m01 = value;
									case 2:
										this->m02 = value;
									case 3:
										this->m03 = value;
								}
							case 1:
								switch (j) {
									case 0:
										this->m10 = value;
									case 1:
										this->m11 = value;
									case 2:
										this->m12 = value;
									case 3:
										this->m13 = value;
								}
							case 2:
								switch (j) {
									case 0:
										this->m20 = value;
									case 1:
										this->m21 = value;
									case 2:
										this->m22 = value;
									case 3:
										this->m23 = value;
								}
							case 3:
								switch (j) {
									case 0:
										this->m30 = value;
									case 1:
										this->m31 = value;
									case 2:
										this->m32 = value;
									case 3:
										this->m33 = value;
								}
						}
					}
					
					void set(float m00, float m01, float m02, float m03,
							float m10, float m11, float m12, float m13,
							float m20, float m21, float m22, float m23,
							float m30, float m31, float m32, float m33){

						this->m00 = m00;
						this->m01 = m01;
						this->m02 = m02;
						this->m03 = m03;
						this->m10 = m10;
						this->m11 = m11;
						this->m12 = m12;
						this->m13 = m13;
						this->m20 = m20;
						this->m21 = m21;
						this->m22 = m22;
						this->m23 = m23;
						this->m30 = m30;
						this->m31 = m31;
						this->m32 = m32;
						this->m33 = m33;
					}
					
					void set(float matrix[4][4]){
						this->m00 = matrix[0][0];
						this->m01 = matrix[0][1];
						this->m02 = matrix[0][2];
						this->m03 = matrix[0][3];
						this->m10 = matrix[1][0];
						this->m11 = matrix[1][1];
						this->m12 = matrix[1][2];
						this->m13 = matrix[1][3];
						this->m20 = matrix[2][0];
						this->m21 = matrix[2][1];
						this->m22 = matrix[2][2];
						this->m23 = matrix[2][3];
						this->m30 = matrix[3][0];
						this->m31 = matrix[3][1];
						this->m32 = matrix[3][2];
						this->m33 = matrix[3][3];
					}
					
					void set(const Matrix4f& matrix){
						this->m00 = matrix.m00;
						this->m01 = matrix.m01;
						this->m02 = matrix.m02;
						this->m03 = matrix.m03;
						this->m10 = matrix.m10;
						this->m11 = matrix.m11;
						this->m12 = matrix.m12;
						this->m13 = matrix.m13;
						this->m20 = matrix.m20;
						this->m21 = matrix.m21;
						this->m22 = matrix.m22;
						this->m23 = matrix.m23;
						this->m30 = matrix.m30;
						this->m31 = matrix.m31;
						this->m32 = matrix.m32;
						this->m33 = matrix.m33;
					}
					
					void transpose(){
						float tmp = m01;
						m01 = m10;
						m10 = tmp;

						tmp = m02;
						m02 = m20;
						m20 = tmp;

						tmp = m03;
						m03 = m30;
						m30 = tmp;

						tmp = m12;
						m12 = m21;
						m21 = tmp;

						tmp = m13;
						m13 = m31;
						m31 = tmp;

						tmp = m23;
						m23 = m32;
						m32 = tmp;
					}
					
					void loadIdentity(){
						m01 = m02 = m03 = 0.0f;
						m10 = m12 = m13 = 0.0f;
						m20 = m21 = m23 = 0.0f;
						m30 = m31 = m32 = 0.0f;
						m00 = m11 = m22 = m33 = 1.0f;
					}
					
					void fromFrustum(float near, float far, float left, float right, float top, float bottom, 
										bool parallel){
						loadIdentity();
						if (parallel) {
							// scale
							m00 = 2.0f / (right - left);
							//m11 = 2.0f / (bottom - top);
							m11 = 2.0f / (top - bottom);
							m22 = -2.0f / (far - near);
							m33 = 1.0f;

							// translation
							m03 = -(right + left) / (right - left);
							//m31 = -(bottom + top) / (bottom - top);
							m13 = -(top + bottom) / (top - bottom);
							m23 = -(far + near) / (far - near);
						} else {
							m00 = (2.0f * near) / (right - left);
							m11 = (2.0f * near) / (top - bottom);
							m32 = -1.0f;
							m33 = -0.0f;

							// A
							m02 = (right + left) / (right - left);

							// B 
							m12 = (top + bottom) / (top - bottom);

							// C
							m22 = -(far + near) / (far - near);

							// D
							m23 = -(2.0f * far * near) / (far - near);
						}
					}
					
					void mult(float scalar){
						m00 *= scalar;
						m01 *= scalar;
						m02 *= scalar;
						m03 *= scalar;
						m10 *= scalar;
						m11 *= scalar;
						m12 *= scalar;
						m13 *= scalar;
						m20 *= scalar;
						m21 *= scalar;
						m22 *= scalar;
						m23 *= scalar;
						m30 *= scalar;
						m31 *= scalar;
						m32 *= scalar;
						m33 *= scalar;
					}
					
					Matrix4f mult(Matrix4f in2){
						float temp00, temp01, temp02, temp03;
						float temp10, temp11, temp12, temp13;
						float temp20, temp21, temp22, temp23;
						float temp30, temp31, temp32, temp33;

						temp00 = m00 * in2.m00
								+ m01 * in2.m10
								+ m02 * in2.m20
								+ m03 * in2.m30;
						temp01 = m00 * in2.m01
								+ m01 * in2.m11
								+ m02 * in2.m21
								+ m03 * in2.m31;
						temp02 = m00 * in2.m02
								+ m01 * in2.m12
								+ m02 * in2.m22
								+ m03 * in2.m32;
						temp03 = m00 * in2.m03
								+ m01 * in2.m13
								+ m02 * in2.m23
								+ m03 * in2.m33;

						temp10 = m10 * in2.m00
								+ m11 * in2.m10
								+ m12 * in2.m20
								+ m13 * in2.m30;
						temp11 = m10 * in2.m01
								+ m11 * in2.m11
								+ m12 * in2.m21
								+ m13 * in2.m31;
						temp12 = m10 * in2.m02
								+ m11 * in2.m12
								+ m12 * in2.m22
								+ m13 * in2.m32;
						temp13 = m10 * in2.m03
								+ m11 * in2.m13
								+ m12 * in2.m23
								+ m13 * in2.m33;

						temp20 = m20 * in2.m00
								+ m21 * in2.m10
								+ m22 * in2.m20
								+ m23 * in2.m30;
						temp21 = m20 * in2.m01
								+ m21 * in2.m11
								+ m22 * in2.m21
								+ m23 * in2.m31;
						temp22 = m20 * in2.m02
								+ m21 * in2.m12
								+ m22 * in2.m22
								+ m23 * in2.m32;
						temp23 = m20 * in2.m03
								+ m21 * in2.m13
								+ m22 * in2.m23
								+ m23 * in2.m33;

						temp30 = m30 * in2.m00
								+ m31 * in2.m10
								+ m32 * in2.m20
								+ m33 * in2.m30;
						temp31 = m30 * in2.m01
								+ m31 * in2.m11
								+ m32 * in2.m21
								+ m33 * in2.m31;
						temp32 = m30 * in2.m02
								+ m31 * in2.m12
								+ m32 * in2.m22
								+ m33 * in2.m32;
						temp33 = m30 * in2.m03
								+ m31 * in2.m13
								+ m32 * in2.m23
								+ m33 * in2.m33;

						this->m00 = temp00;
						this->m01 = temp01;
						this->m02 = temp02;
						this->m03 = temp03;
						this->m10 = temp10;
						this->m11 = temp11;
						this->m12 = temp12;
						this->m13 = temp13;
						this->m20 = temp20;
						this->m21 = temp21;
						this->m22 = temp22;
						this->m23 = temp23;
						this->m30 = temp30;
						this->m31 = temp31;
						this->m32 = temp32;
						this->m33 = temp33;
					}
					
					Matrix4f invert(){
						return invert(Matrix4f());
					}
					
					Matrix4f invert(Matrix4f store){
						// float fA0 = m00 * m11 - m01 * m10;
						// float fA1 = m00 * m12 - m02 * m10;
						// float fA2 = m00 * m13 - m03 * m10;
						// float fA3 = m01 * m12 - m02 * m11;
						// float fA4 = m01 * m13 - m03 * m11;
						// float fA5 = m02 * m13 - m03 * m12;
						// float fB0 = m20 * m31 - m21 * m30;
						// float fB1 = m20 * m32 - m22 * m30;
						// float fB2 = m20 * m33 - m23 * m30;
						// float fB3 = m21 * m32 - m22 * m31;
						// float fB4 = m21 * m33 - m23 * m31;
						// float fB5 = m22 * m33 - m23 * m32;
						// float fDet = fA0 * fB5 - fA1 * fB4 + fA2 * fB3 + fA3 * fB2 - fA4 * fB1 + fA5 * fB0;

						// if (FastMath.abs(fDet) <= 0f) {
							// throw new ArithmeticException("This matrix cannot be inverted");
						// }

						// store.m00 = +m11 * fB5 - m12 * fB4 + m13 * fB3;
						// store.m10 = -m10 * fB5 + m12 * fB2 - m13 * fB1;
						// store.m20 = +m10 * fB4 - m11 * fB2 + m13 * fB0;
						// store.m30 = -m10 * fB3 + m11 * fB1 - m12 * fB0;
						// store.m01 = -m01 * fB5 + m02 * fB4 - m03 * fB3;
						// store.m11 = +m00 * fB5 - m02 * fB2 + m03 * fB1;
						// store.m21 = -m00 * fB4 + m01 * fB2 - m03 * fB0;
						// store.m31 = +m00 * fB3 - m01 * fB1 + m02 * fB0;
						// store.m02 = +m31 * fA5 - m32 * fA4 + m33 * fA3;
						// store.m12 = -m30 * fA5 + m32 * fA2 - m33 * fA1;
						// store.m22 = +m30 * fA4 - m31 * fA2 + m33 * fA0;
						// store.m32 = -m30 * fA3 + m31 * fA1 - m32 * fA0;
						// store.m03 = -m21 * fA5 + m22 * fA4 - m23 * fA3;
						// store.m13 = +m20 * fA5 - m22 * fA2 + m23 * fA1;
						// store.m23 = -m20 * fA4 + m21 * fA2 - m23 * fA0;
						// store.m33 = +m20 * fA3 - m21 * fA1 + m22 * fA0;

						// float fInvDet = 1.0f / fDet;
						// store.multLocal(fInvDet);

						return store;
					}
					
					Matrix4f invertLocal(){

						// float fA0 = m00 * m11 - m01 * m10;
						// float fA1 = m00 * m12 - m02 * m10;
						// float fA2 = m00 * m13 - m03 * m10;
						// float fA3 = m01 * m12 - m02 * m11;
						// float fA4 = m01 * m13 - m03 * m11;
						// float fA5 = m02 * m13 - m03 * m12;
						// float fB0 = m20 * m31 - m21 * m30;
						// float fB1 = m20 * m32 - m22 * m30;
						// float fB2 = m20 * m33 - m23 * m30;
						// float fB3 = m21 * m32 - m22 * m31;
						// float fB4 = m21 * m33 - m23 * m31;
						// float fB5 = m22 * m33 - m23 * m32;
						// float fDet = fA0 * fB5 - fA1 * fB4 + fA2 * fB3 + fA3 * fB2 - fA4 * fB1 + fA5 * fB0;

						// if (FastMath.abs(fDet) <= 0f) {
							// return zero();
						// }

						// float f00 = +m11 * fB5 - m12 * fB4 + m13 * fB3;
						// float f10 = -m10 * fB5 + m12 * fB2 - m13 * fB1;
						// float f20 = +m10 * fB4 - m11 * fB2 + m13 * fB0;
						// float f30 = -m10 * fB3 + m11 * fB1 - m12 * fB0;
						// float f01 = -m01 * fB5 + m02 * fB4 - m03 * fB3;
						// float f11 = +m00 * fB5 - m02 * fB2 + m03 * fB1;
						// float f21 = -m00 * fB4 + m01 * fB2 - m03 * fB0;
						// float f31 = +m00 * fB3 - m01 * fB1 + m02 * fB0;
						// float f02 = +m31 * fA5 - m32 * fA4 + m33 * fA3;
						// float f12 = -m30 * fA5 + m32 * fA2 - m33 * fA1;
						// float f22 = +m30 * fA4 - m31 * fA2 + m33 * fA0;
						// float f32 = -m30 * fA3 + m31 * fA1 - m32 * fA0;
						// float f03 = -m21 * fA5 + m22 * fA4 - m23 * fA3;
						// float f13 = +m20 * fA5 - m22 * fA2 + m23 * fA1;
						// float f23 = -m20 * fA4 + m21 * fA2 - m23 * fA0;
						// float f33 = +m20 * fA3 - m21 * fA1 + m22 * fA0;

						// m00 = f00;
						// m01 = f01;
						// m02 = f02;
						// m03 = f03;
						// m10 = f10;
						// m11 = f11;
						// m12 = f12;
						// m13 = f13;
						// m20 = f20;
						// m21 = f21;
						// m22 = f22;
						// m23 = f23;
						// m30 = f30;
						// m31 = f31;
						// m32 = f32;
						// m33 = f33;

						// float fInvDet = 1.0f / fDet;
						// multLocal(fInvDet);

						return *this;
					}
					
					void adjoint(){
						float fA0 = m00 * m11 - m01 * m10;
						float fA1 = m00 * m12 - m02 * m10;
						float fA2 = m00 * m13 - m03 * m10;
						float fA3 = m01 * m12 - m02 * m11;
						float fA4 = m01 * m13 - m03 * m11;
						float fA5 = m02 * m13 - m03 * m12;
						float fB0 = m20 * m31 - m21 * m30;
						float fB1 = m20 * m32 - m22 * m30;
						float fB2 = m20 * m33 - m23 * m30;
						float fB3 = m21 * m32 - m22 * m31;
						float fB4 = m21 * m33 - m23 * m31;
						float fB5 = m22 * m33 - m23 * m32;

						this->m00 = +m11 * fB5 - m12 * fB4 + m13 * fB3;
						this->m10 = -m10 * fB5 + m12 * fB2 - m13 * fB1;
						this->m20 = +m10 * fB4 - m11 * fB2 + m13 * fB0;
						this->m30 = -m10 * fB3 + m11 * fB1 - m12 * fB0;
						this->m01 = -m01 * fB5 + m02 * fB4 - m03 * fB3;
						this->m11 = +m00 * fB5 - m02 * fB2 + m03 * fB1;
						this->m21 = -m00 * fB4 + m01 * fB2 - m03 * fB0;
						this->m31 = +m00 * fB3 - m01 * fB1 + m02 * fB0;
						this->m02 = +m31 * fA5 - m32 * fA4 + m33 * fA3;
						this->m12 = -m30 * fA5 + m32 * fA2 - m33 * fA1;
						this->m22 = +m30 * fA4 - m31 * fA2 + m33 * fA0;
						this->m32 = -m30 * fA3 + m31 * fA1 - m32 * fA0;
						this->m03 = -m21 * fA5 + m22 * fA4 - m23 * fA3;
						this->m13 = +m20 * fA5 - m22 * fA2 + m23 * fA1;
						this->m23 = -m20 * fA4 + m21 * fA2 - m23 * fA0;
						this->m33 = +m20 * fA3 - m21 * fA1 + m22 * fA0;
					}
					
					float determinant() const{
						float fA0 = m00 * m11 - m01 * m10;
						float fA1 = m00 * m12 - m02 * m10;
						float fA2 = m00 * m13 - m03 * m10;
						float fA3 = m01 * m12 - m02 * m11;
						float fA4 = m01 * m13 - m03 * m11;
						float fA5 = m02 * m13 - m03 * m12;
						float fB0 = m20 * m31 - m21 * m30;
						float fB1 = m20 * m32 - m22 * m30;
						float fB2 = m20 * m33 - m23 * m30;
						float fB3 = m21 * m32 - m22 * m31;
						float fB4 = m21 * m33 - m23 * m31;
						float fB5 = m22 * m33 - m23 * m32;
						float fDet = fA0 * fB5 - fA1 * fB4 + fA2 * fB3 + fA3 * fB2 - fA4 * fB1 + fA5 * fB0;
						return fDet;
					}
					
					void zero(){
						m00 , m01 , m02 , m03 = 0.0f;
						m10 , m11 , m12 , m13 = 0.0f;
						m20 , m21 , m22 , m23 = 0.0f;
						m30 , m31 , m32 , m33 = 0.0f;
					}
					
					void addLocal(Matrix4f mat){
						m00 += mat.m00;
						m01 += mat.m01;
						m02 += mat.m02;
						m03 += mat.m03;
						m10 += mat.m10;
						m11 += mat.m11;
						m12 += mat.m12;
						m13 += mat.m13;
						m20 += mat.m20;
						m21 += mat.m21;
						m22 += mat.m22;
						m23 += mat.m23;
						m30 += mat.m30;
						m31 += mat.m31;
						m32 += mat.m32;
						m33 += mat.m33;
					}
					
					void setScale(float x, float y, float z){
						// TempVars vars = TempVars.get();
						// vars.vect1.set(m00, m10, m20);
						// vars.vect1.normalizeLocal().multLocal(x);
						// m00 = vars.vect1.x;
						// m10 = vars.vect1.y;
						// m20 = vars.vect1.z;

						// vars.vect1.set(m01, m11, m21);
						// vars.vect1.normalizeLocal().multLocal(y);
						// m01 = vars.vect1.x;
						// m11 = vars.vect1.y;
						// m21 = vars.vect1.z;

						// vars.vect1.set(m02, m12, m22);
						// vars.vect1.normalizeLocal().multLocal(z);
						// m02 = vars.vect1.x;
						// m12 = vars.vect1.y;
						// m22 = vars.vect1.z;
						// vars.release();
					}
					
					void setTranslation(float x, float y, float z){
						m03 = x;
						m13 = y;
						m23 = z;
					}
					
					bool isIdentity(){
						return (m00 == 1 && m01 == 0 && m02 == 0 && m03 == 0)
								&& (m10 == 0 && m11 == 1 && m12 == 0 && m13 == 0)
								&& (m20 == 0 && m21 == 0 && m22 == 1 && m23 == 0)
								&& (m30 == 0 && m31 == 0 && m32 == 0 && m33 == 1);
					}
					
					static bool equalIdentity(Matrix4f mat){
						// if (Math.abs(mat.m00 - 1) > 1e-4) {
							// return false;
						// }
						// if (Math.abs(mat.m11 - 1) > 1e-4) {
							// return false;
						// }
						// if (Math.abs(mat.m22 - 1) > 1e-4) {
							// return false;
						// }
						// if (Math.abs(mat.m33 - 1) > 1e-4) {
							// return false;
						// }

						// if (Math.abs(mat.m01) > 1e-4) {
							// return false;
						// }
						// if (Math.abs(mat.m02) > 1e-4) {
							// return false;
						// }
						// if (Math.abs(mat.m03) > 1e-4) {
							// return false;
						// }

						// if (Math.abs(mat.m10) > 1e-4) {
							// return false;
						// }
						// if (Math.abs(mat.m12) > 1e-4) {
							// return false;
						// }
						// if (Math.abs(mat.m13) > 1e-4) {
							// return false;
						// }

						// if (Math.abs(mat.m20) > 1e-4) {
							// return false;
						// }
						// if (Math.abs(mat.m21) > 1e-4) {
							// return false;
						// }
						// if (Math.abs(mat.m23) > 1e-4) {
							// return false;
						// }

						// if (Math.abs(mat.m30) > 1e-4) {
							// return false;
						// }
						// if (Math.abs(mat.m31) > 1e-4) {
							// return false;
						// }
						// if (Math.abs(mat.m32) > 1e-4) {
							// return false;
						// }

						return true;
					}
					
					class MRow{
						friend class Matrix4f;
						public:
							float& operator[](int y){
								if(x == 0 && y == 0){
									return parent.m00;
								}else if(x == 0 && y == 1){
									return parent.m01;
								}else if(x == 0 && y == 2){
									return parent.m02;
								}else if(x == 0 && y == 3){
									return parent.m03;
								}else if(x == 1 && y == 0){
									return parent.m10;
								}else if(x == 1 && y == 1){
									return parent.m11;
								}else if(x == 1 && y == 2){
									return parent.m12;
								}else if(x == 1 && y == 3){
									return parent.m13;
								}else if(x == 2 && y == 0){
									return parent.m20;
								}else if(x == 2 && y == 1){
									return parent.m21;
								}else if(x == 2 && y == 2){
									return parent.m22;
								}else if(x == 2 && y == 3){
									return parent.m23;
								}else if(x == 3 && y == 0){
									return parent.m30;
								}else if(x == 3 && y == 1){
									return parent.m31;
								}else if(x == 3 && y == 2){
									return parent.m32;
								}else if(x == 3 && y == 3){
									return parent.m33;
								}
								return parent.m00;
							}
						private:
							MRow(Matrix4f &parent_, int row_) : parent(parent_),x(row_){}

							Matrix4f& parent;
							int x;
					};
					
					MRow operator[](int row){
						return MRow(*this, row);
					}
				
			};

			const Matrix4f Matrix4f::ZERO = Matrix4f(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			const Matrix4f Matrix4f::IDENTITY = Matrix4f();

		}

	}

}