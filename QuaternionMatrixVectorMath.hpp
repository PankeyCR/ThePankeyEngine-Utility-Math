
#pragma once

// #include "Matrix3f.hpp"
// #include "Matrix4f.hpp"
#include "Quaternion.hpp"
#include "Vector2f.hpp"
#include "Vector3f.hpp"

namespace pankey{

	namespace Utility{

		namespace Math{

			class QuaternionMatrixVectorMath{
				public:

					static Vector3f cross(const Vector2f& a_vector, const Vector2f& a_cross){
						return Vector3f(0, 0, a_vector.determinant(a_cross));
					}
					
					// static Quaternion fromRotationMatrix(Matrix3f matrix){
					// 	Quaternion i_quat;
					// 	i_quat.fromRotationMatrix(matrix.m00, matrix.m01, matrix.m02, matrix.m10,
					// 			matrix.m11, matrix.m12, matrix.m20, matrix.m21, matrix.m22);
					// 	return i_quat;
					// }
					
					// static Matrix3f toRotationMatrix3f(Quaternion a_quaternion){
					// 	float normm = a_quaternion.norm();
					// 	// we explicitly test norm against one here, saving a division
					// 	// at the cost of a test and branch.  Is it worth it?
					// 	float s = (normm == 1.0f) ? 2.0f : (normm > 0.0f) ? 2.0f / normm : 0.0f;

					// 	// compute xs/ys/zs first to save 6 multiplications, since xs/ys/zs
					// 	// will be used 2-4 times each.
					// 	float xs = a_quaternion.x * s;
					// 	float ys = a_quaternion.y * s;
					// 	float zs = a_quaternion.z * s;
					// 	float xx = a_quaternion.x * xs;
					// 	float xy = a_quaternion.x * ys;
					// 	float xz = a_quaternion.x * zs;
					// 	float xw = a_quaternion.w * xs;
					// 	float yy = a_quaternion.y * ys;
					// 	float yz = a_quaternion.y * zs;
					// 	float yw = a_quaternion.w * ys;
					// 	float zz = a_quaternion.z * zs;
					// 	float zw = a_quaternion.w * zs;
					// 	Matrix3f result;
					// 	// using s=2/norm (instead of 1/norm) saves 9 multiplications by 2 here
					// 	result.m00 = 1 - (yy + zz);
					// 	result.m01 = (xy - zw);
					// 	result.m02 = (xz + yw);
					// 	result.m10 = (xy + zw);
					// 	result.m11 = 1 - (xx + zz);
					// 	result.m12 = (yz - xw);
					// 	result.m20 = (xz - yw);
					// 	result.m21 = (yz + xw);
					// 	result.m22 = 1 - (xx + yy);

					// 	return Matrix3f(result.m00, result.m01, result.m02, result.m10, result.m11,
					// 		result.m12, result.m20, result.m21, result.m22);
					// }
					
					
					// Matrix4f toTransformMatrix4f(Quaternion a_quaternion){

					// 	Matrix4f store;
					// 	float normm = a_quaternion.norm();
					// 	// we explicitly test norm against one here, saving a division
					// 	// at the cost of a test and branch.  Is it worth it?
					// 	float s = (normm == 1.0f) ? 2.0f : (normm > 0.0f) ? 2.0f / normm : 0.0f;

					// 	// compute xs/ys/zs first to save 6 multiplications, since xs/ys/zs
					// 	// will be used 2-4 times each.
					// 	float xs = a_quaternion.x * s;
					// 	float ys = a_quaternion.y * s;
					// 	float zs = a_quaternion.z * s;
					// 	float xx = a_quaternion.x * xs;
					// 	float xy = a_quaternion.x * ys;
					// 	float xz = a_quaternion.x * zs;
					// 	float xw = a_quaternion.w * xs;
					// 	float yy = a_quaternion.y * ys;
					// 	float yz = a_quaternion.y * zs;
					// 	float yw = a_quaternion.w * ys;
					// 	float zz = a_quaternion.z * zs;
					// 	float zw = a_quaternion.w * zs;
					// 	// using s=2/norm (instead of 1/norm) saves 9 multiplications by 2 here
					// 	store.m00 = 1 - (yy + zz);
					// 	store.m01 = (xy - zw);
					// 	store.m02 = (xz + yw);
					// 	store.m10 = (xy + zw);
					// 	store.m11 = 1 - (xx + zz);
					// 	store.m12 = (yz - xw);
					// 	store.m20 = (xz - yw);
					// 	store.m21 = (yz + xw);
					// 	store.m22 = 1 - (xx + yy);

					// 	return Matrix4f(store.m00, store.m01, store.m02, store.m03, 
					// 					store.m10, store.m11, store.m12, store.m13, 
					// 					store.m20, store.m21, store.m22, store.m23, 
					// 					store.m30, store.m31, store.m32, store.m33);
					// }
					
					// Matrix4f toRotationMatrix4f(Quaternion a_quaternion){
					// 	Matrix4f store;
					// 	// TempVars tempv = TempVars.get();
					// 	// Vector3f originalScale = tempv.vect1;

					// 	// result.toScaleVector(originalScale);
					// 	// result.setScale(1, 1, 1);
					// 	// float normm = norm();
					// 	////we explicitly test norm against one here, saving a division
					// 	////at the cost of a test and branch.  Is it worth it?
					// 	// float s = (normm == 1f) ? 2f : (normm > 0f) ? 2f / normm : 0;

					// 	////compute xs/ys/zs first to save 6 multiplications, since xs/ys/zs
					// 	////will be used 2-4 times each.
					// 	// float xs = x * s;
					// 	// float ys = y * s;
					// 	// float zs = z * s;
					// 	// float xx = x * xs;
					// 	// float xy = x * ys;
					// 	// float xz = x * zs;
					// 	// float xw = w * xs;
					// 	// float yy = y * ys;
					// 	// float yz = y * zs;
					// 	// float yw = w * ys;
					// 	// float zz = z * zs;
					// 	// float zw = w * zs;

					// 	////using s=2/norm (instead of 1/norm) saves 9 multiplications by 2 here
					// 	// result.m00 = 1 - (yy + zz);
					// 	// result.m01 = (xy - zw);
					// 	// result.m02 = (xz + yw);
					// 	// result.m10 = (xy + zw);
					// 	// result.m11 = 1 - (xx + zz);
					// 	// result.m12 = (yz - xw);
					// 	// result.m20 = (xz - yw);
					// 	// result.m21 = (yz + xw);
					// 	// result.m22 = 1 - (xx + yy);

					// 	// result.setScale(originalScale);

					// 	// tempv.release();

					// 	return Matrix4f(store.m00, store.m01, store.m02, store.m03, 
					// 					store.m10, store.m11, store.m12, store.m13, 
					// 					store.m20, store.m21, store.m22, store.m23, 
					// 					store.m30, store.m31, store.m32, store.m33);
					// }
					
					// Vector3f getRotationColumn(Quaternion a_quaternion, int i){
					// 	Vector3f store;

					// 	float normm = a_quaternion.norm();
					// 	if (normm != 1.0f) {
					// 		normm = FastMonkeyMath::invSqrt(normm);
					// 	}

					// 	float xx = a_quaternion.x * a_quaternion.x * normm;
					// 	float xy = a_quaternion.x * a_quaternion.y * normm;
					// 	float xz = a_quaternion.x * a_quaternion.z * normm;
					// 	float xw = a_quaternion.x * a_quaternion.w * normm;
					// 	float yy = a_quaternion.y * a_quaternion.y * normm;
					// 	float yz = a_quaternion.y * a_quaternion.z * normm;
					// 	float yw = a_quaternion.y * a_quaternion.w * normm;
					// 	float zz = a_quaternion.z * a_quaternion.z * normm;
					// 	float zw = a_quaternion.z * a_quaternion.w * normm;

					// 	switch (i) {
					// 		case 0:
					// 			store.x = 1 - 2 * (yy + zz);
					// 			store.y = 2 * (xy + zw);
					// 			store.z = 2 * (xz - yw);
					// 			break;
					// 		case 1:
					// 			store.x = 2 * (xy - zw);
					// 			store.y = 1 - 2 * (xx + zz);
					// 			store.z = 2 * (yz + xw);
					// 			break;
					// 		case 2:
					// 			store.x = 2 * (xz + yw);
					// 			store.y = 2 * (yz - xw);
					// 			store.z = 1 - 2 * (xx + yy);
					// 			break;
					// 		default:
					// 			return Vector3f(store.x, store.y, store.z);
					// 			//logger.warning("Invalid column index.");
					// 			//throw new IllegalArgumentException("Invalid column index. " + i);
					// 	}

					// 	return Vector3f(store.x, store.y, store.z);
					// }

					
					// Quaternion fromAngleAxis(float angle, Vector3f axis){
					// 	Vector3f normAxis = axis.normalize();
					// 	return this->fromAngleNormalAxis(angle, normAxis);
					// }
					
					// Quaternion fromAngleNormalAxis(float angle, Vector3f axis){
					// 	if (axis.x == 0 && axis.y == 0 && axis.z == 0) {
					// 		//this->loadIdentity();
					// 		return Quaternion(0, 0, 0, 1);
					// 	} else {
					// 		float halfAngle = 0.5f * angle;
					// 		float sinn = sin(halfAngle);
					// 		float sw = cos(halfAngle);
					// 		float sx = sinn * axis.x;
					// 		float sy = sinn * axis.y;
					// 		float sz = sinn * axis.z;
					// 		return Quaternion(sx, sy, sz, sw);
					// 	}
					// }

					
					// Quaternion fromAngleAxisLocal(float angle, Vector3f axis){
					// 	Vector3f normAxis = axis.normalize();
					// 	return this->fromAngleNormalAxisLocal(angle, normAxis);
					// }
					
					// Quaternion fromAngleNormalAxisLocal(float angle, Vector3f axis){
					// 	if (axis.x == 0 && axis.y == 0 && axis.z == 0) {
					// 		this->loadIdentity();
					// 	} else {
					// 		float halfAngle = 0.5f * angle;
					// 		float sinn = sin(halfAngle);
					// 		this->w = cos(halfAngle);
					// 		this->x = sinn * axis.x;
					// 		this->y = sinn * axis.y;
					// 		this->z = sinn * axis.z;
					// 	}
					// 	return Quaternion(this->x, this->y, this->z, this->w);
					// }
					
					// Vector3f toVector3fAxis(){
					// 	Vector3f axisStore;
					// 	float sqrLength = this->x * this->x + this->y * this->y + this->z * this->z;
					// 	if (sqrLength == 0.0f) {
					// 			axisStore.x = 1.0f;
					// 			axisStore.y = 0.0f;
					// 			axisStore.z = 0.0f;
					// 	} else {
					// 			float invLength = (1.0f / sqrt(sqrLength));
					// 			axisStore.x = this->x * invLength;
					// 			axisStore.y = this->y * invLength;
					// 			axisStore.z = this->z * invLength;
					// 	}

					// 	return axisStore;
					// }
					
					
					// Quaternion apply(Matrix3f matrix){
					// 	float oldX = this->x, oldY = this->y, oldZ = this->z, oldW = this->w;
					// 	Quaternion temp = this->fromRotationMatrix(matrix);

					// 	float ox = oldX * temp.w + oldY * temp.z - oldZ * temp.y + oldW * temp.x;
					// 	float oy = -oldX * temp.z + oldY * temp.w + oldZ * temp.x + oldW * temp.y;
					// 	float oz = oldX * temp.y - oldY * temp.x + oldZ * temp.w + oldW * temp.z;
					// 	float ow = -oldX * temp.x - oldY * temp.y - oldZ * temp.z + oldW * temp.w;
					// 	return Quaternion(ox, oy, oz, ow);
					// }
					
					// Quaternion applyLocal(Matrix3f matrix){
					// 	float oldX = this->x, oldY = this->y, oldZ = this->z, oldW = this->w;
					// 	this->fromRotationMatrixLocal(matrix);
					// 	float tempX = this->x, tempY = this->y, tempZ = this->z, tempW = this->w;

					// 	this->x = oldX * tempW + oldY * tempZ - oldZ * tempY + oldW * tempX;
					// 	this->y = -oldX * tempZ + oldY * tempW + oldZ * tempX + oldW * tempY;
					// 	this->z = oldX * tempY - oldY * tempX + oldZ * tempW + oldW * tempZ;
					// 	this->w = -oldX * tempX - oldY * tempY - oldZ * tempZ + oldW * tempW;
					// 	return Quaternion(this->x, this->y, this->z, this->w);
					// }
					
					// Quaternion fromAxes(Vector3f xAxis, Vector3f yAxis, Vector3f zAxis){
					// 	return this->fromRotationMatrix(xAxis.x, yAxis.x, zAxis.x, xAxis.y, yAxis.y,
					// 			zAxis.y, xAxis.z, yAxis.z, zAxis.z);
					// }
					
					// Quaternion fromAxesLocal(Vector3f xAxis, Vector3f yAxis, Vector3f zAxis){
					// 	return this->fromRotationMatrixLocal(xAxis.x, yAxis.x, zAxis.x, xAxis.y, yAxis.y,
					// 			zAxis.y, xAxis.z, yAxis.z, zAxis.z);
					// }
					
					// Vector3f mult(Vector3f v){
					// 	Vector3f store;
					// 	if (v.x == 0 && v.y == 0 && v.z == 0) {
					// 		store.set(0, 0, 0);
					// 	} else {
					// 		float vx = v.x, vy = v.y, vz = v.z;
					// 		store.x = w * w * vx + 2 * y * w * vz - 2 * z * w * vy + x * x
					// 				* vx + 2 * y * x * vy + 2 * z * x * vz - z * z * vx - y
					// 				* y * vx;
					// 		store.y = 2 * x * y * vx + y * y * vy + 2 * z * y * vz + 2 * w
					// 				* z * vx - z * z * vy + w * w * vy - 2 * x * w * vz - x
					// 				* x * vy;
					// 		store.z = 2 * x * z * vx + 2 * y * z * vy + z * z * vz - 2 * w
					// 				* y * vx - y * y * vz + 2 * w * x * vy - x * x * vz + w
					// 				* w * vz;
					// 	}
					// 	return Vector3f(store.x, store.y, store.z);
					// }
					
					
					// Vector3f multLocal(Vector3f v){
					// 	float tempX, tempY;
					// 	tempX = w * w * v.x + 2 * y * w * v.z - 2 * z * w * v.y + x * x * v.x
					// 			+ 2 * y * x * v.y + 2 * z * x * v.z - z * z * v.x - y * y * v.x;
					// 	tempY = 2 * x * y * v.x + y * y * v.y + 2 * z * y * v.z + 2 * w * z
					// 			* v.x - z * z * v.y + w * w * v.y - 2 * x * w * v.z - x * x
					// 			* v.y;
					// 	v.z = 2 * x * z * v.x + 2 * y * z * v.y + z * z * v.z - 2 * w * y * v.x
					// 			- y * y * v.z + 2 * w * x * v.y - x * x * v.z + w * w * v.z;
					// 	v.x = tempX;
					// 	v.y = tempY;
					// 	return Vector3f(v.x, v.y, v.z);
					// }
					
					// Quaternion mult(Quaternion vec, Matrix4f matrix){
					// 	Quaternion store;
					// 	float x = matrix.m00 * vec.x + matrix.m10 * vec.y + matrix.m20 * vec.z + matrix.m30 * vec.w;
					// 	float y = matrix.m01 * vec.x + matrix.m11 * vec.y + matrix.m21 * vec.z + matrix.m31 * vec.w;
					// 	float z = matrix.m02 * vec.x + matrix.m12 * vec.y + matrix.m22 * vec.z + matrix.m32 * vec.w;
					// 	float w = matrix.m03 * vec.x + matrix.m13 * vec.y + matrix.m23 * vec.z + matrix.m33 * vec.w;
					// 	store.x = x;
					// 	store.y = y;
					// 	store.z = z;
					// 	store.w = w;

					// 	return store;
					// }
					
					// Quaternion toRotationQuat(Matrix4f matrix){
					// 	Quaternion quat;
					// 	quat.fromRotationMatrix(matrix.toRotationMatrix());
					// 	return quat;
					// }
					
					// void toRotationQuat(Quaternion& q, Matrix4f matrix){
					// 	q.fromRotationMatrix(matrix.toRotationMatrix());
					// }
					
					// // void setRotationQuaternion(Matrix4f matrix){
					// 	// Quaternion quat;
					// 	// matrix.toRotationMatrix(matrix);
					// 	// set(quat);
					// // }
					
					// // Matrix4f multLocal(Matrix4f matrix, Quaternion rotation){
					// 	// Vector3f axis;
					// 	// float angle = rotation.toAngleAxis(axis);
					// 	// Matrix4f m;
					// 	// m.fromAngleAxis(angle, axis);
					// 	// matrix.multLocal(m);
					// 	// return matrix;
					// // }
					
					// Quaternion oppositeLocal(){
					// 	Quaternion store;

					// 	Vector3f axis = toVector3fAxis();
					// 	float angle = toAngleAxis();

					// 	store.fromAngleAxis(PI + angle, axis);
					// 	this->x = store.x;
					// 	this->y = store.y;
					// 	this->z = store.z;
					// 	this->w = store.w;
					// 	return Quaternion(this->x, this->y, this->z, this->w);
					// }

					//matrix3f
					
					
					Vector3f getColumn(int i){
						Vector3f store;
						switch (i) {
							case 0:
								store.x = m00;
								store.y = m10;
								store.z = m20;
								break;
							case 1:
								store.x = m01;
								store.y = m11;
								store.z = m21;
								break;
							case 2:
								store.x = m02;
								store.y = m12;
								store.z = m22;
								break;
							default:
							return Vector3f(store.x, store.y, store.z);
						}
						return Vector3f(store.x, store.y, store.z);
					}
					
					Vector3f getRow(int i){
						Vector3f store;
						switch (i) {
							case 0:
								store.x = m00;
								store.y = m01;
								store.z = m02;
								break;
							case 1:
								store.x = m10;
								store.y = m11;
								store.z = m12;
								break;
							case 2:
								store.x = m20;
								store.y = m21;
								store.z = m22;
								break;
							default:
								return Vector3f(store.x, store.y, store.z);
						}
						return Vector3f(store.x, store.y, store.z);
					}

					Matrix3f setColumn(int i, Vector3f column){
						switch (i) {
							case 0:
								this->m00 = column.x;
								this->m10 = column.y;
								this->m20 = column.z;
								break;
							case 1:
								this->m01 = column.x;
								this->m11 = column.y;
								this->m21 = column.z;
								break;
							case 2:
								this->m02 = column.x;
								this->m12 = column.y;
								this->m22 = column.z;
								break;
							default:
								return *this;
						}
						return *this;
					}
					
					Matrix3f setRow(int i, Vector3f row){
						switch (i) {
							case 0:
								this->m00 = row.x;
								this->m01 = row.y;
								this->m02 = row.z;
								break;
							case 1:
								this->m10 = row.x;
								this->m11 = row.y;
								this->m12 = row.z;
								break;
							case 2:
								this->m20 = row.x;
								this->m21 = row.y;
								this->m22 = row.z;
								break;
							default:
								return *this;
						}
						return *this;
					}
					
					Matrix3f fromAxes(Vector3f uAxis, Vector3f vAxis, Vector3f wAxis){
						this->m00 = uAxis.x;
						this->m10 = uAxis.y;
						this->m20 = uAxis.z;

						this->m01 = vAxis.x;
						this->m11 = vAxis.y;
						this->m21 = vAxis.z;

						this->m02 = wAxis.x;
						this->m12 = wAxis.y;
						this->m22 = wAxis.z;
						return *this;
					}
					
					
					Matrix3f fromAngleAxis(float angle, Vector3f axis){
						Vector3f normAxis = axis.normalize();
						return this->fromAngleNormalAxis(angle, normAxis);
					}
					
					Matrix3f fromAngleNormalAxis(float angle, Vector3f axis){
						float fCos = cos(angle);
						float fSin = sin(angle);
						// float fCos = FastMath.cos(angle);
						// float fSin = FastMath.sin(angle);
						float fOneMinusCos = ((float) 1.0f) - fCos;
						float fX2 = axis.x * axis.x;
						float fY2 = axis.y * axis.y;
						float fZ2 = axis.z * axis.z;
						float fXYM = axis.x * axis.y * fOneMinusCos;
						float fXZM = axis.x * axis.z * fOneMinusCos;
						float fYZM = axis.y * axis.z * fOneMinusCos;
						float fXSin = axis.x * fSin;
						float fYSin = axis.y * fSin;
						float fZSin = axis.z * fSin;

						float fm00 = fX2 * fOneMinusCos + fCos;
						float fm01 = fXYM - fZSin;
						float fm02 = fXZM + fYSin;
						float fm10 = fXYM + fZSin;
						float fm11 = fY2 * fOneMinusCos + fCos;
						float fm12 = fYZM - fXSin;
						float fm20 = fXZM - fYSin;
						float fm21 = fYZM + fXSin;
						float fm22 = fZ2 * fOneMinusCos + fCos;
						return Matrix3f(fm00, fm01, fm02, 
										fm10, fm11, fm12, 
										fm20, fm21, fm22);
					}
					
					
					Matrix3f fromAngleAxisLocal(float angle, Vector3f axis){
						Vector3f normAxis = axis.normalize();
						return this->fromAngleNormalAxisLocal(angle, normAxis);
					}
					
					Matrix3f fromAngleNormalAxisLocal(float angle, Vector3f axis){
						float fCos = cos(angle);
						float fSin = sin(angle);
						// float fCos = FastMath.cos(angle);
						// float fSin = FastMath.sin(angle);
						float fOneMinusCos = ((float) 1.0f) - fCos;
						float fX2 = axis.x * axis.x;
						float fY2 = axis.y * axis.y;
						float fZ2 = axis.z * axis.z;
						float fXYM = axis.x * axis.y * fOneMinusCos;
						float fXZM = axis.x * axis.z * fOneMinusCos;
						float fYZM = axis.y * axis.z * fOneMinusCos;
						float fXSin = axis.x * fSin;
						float fYSin = axis.y * fSin;
						float fZSin = axis.z * fSin;

						this->m00 = fX2 * fOneMinusCos + fCos;
						this->m01 = fXYM - fZSin;
						this->m02 = fXZM + fYSin;
						this->m10 = fXYM + fZSin;
						this->m11 = fY2 * fOneMinusCos + fCos;
						this->m12 = fYZM - fXSin;
						this->m20 = fXZM - fYSin;
						this->m21 = fYZM + fXSin;
						this->m22 = fZ2 * fOneMinusCos + fCos;
						return *this;
					}
					
					Vector3f mult(Vector3f vec){
						float x = vec.x;
						float y = vec.y;
						float z = vec.z;

						float nx = this->m00 * x + this->m01 * y + this->m02 * z;
						float ny = this->m10 * x + this->m11 * y + this->m12 * z;
						float nz = this->m20 * x + this->m21 * y + this->m22 * z;
						return Vector3f(nx , ny , nz);
					}
					
					Matrix3f fromStartEndVectors(Vector3f start, Vector3f end){
						Matrix3f store = Matrix3f(this->m00, this->m01, this->m02, 
										this->m10, this->m11, this->m12, 
										this->m20, this->m21, this->m22);
						store.fromStartEndVectors(start, end);
						return Matrix3f(store.m00, store.m01, store.m02, 
										store.m10, store.m11, store.m12, 
										store.m20, store.m21, store.m22);
					}
					
					Matrix3f fromStartEndVectorsLocal(Vector3f start, Vector3f end){
						Vector3f v = start.cross(end);
						float e, h, f;

						//start.cross(end, v);
						e = start.dot(end);
						f = (e < 0) ? -e : e;

						// if "from" and "to" vectors are nearly parallel
						if (f > 1.0f - ZERO_TOLERANCE) {
							Vector3f u = Vector3f();
							Vector3f x = Vector3f();
							float c1, c2, c3; // coefficients for later use 
							int i, j;

							x.x = (start.x > 0.0) ? start.x : -start.x;
							x.y = (start.y > 0.0) ? start.y : -start.y;
							x.z = (start.z > 0.0) ? start.z : -start.z;

							if (x.x < x.y) {
								if (x.x < x.z) {
									x.x = 1.0f;
									x.y = x.z = 0.0f;
								} else {
									x.z = 1.0f;
									x.x = x.y = 0.0f;
								}
							} else {
								if (x.y < x.z) {
									x.y = 1.0f;
									x.x = x.z = 0.0f;
								} else {
									x.z = 1.0f;
									x.x = x.y = 0.0f;
								}
							}

							u.x = x.x - start.x;
							u.y = x.y - start.y;
							u.z = x.z - start.z;
							v.x = x.x - end.x;
							v.y = x.y - end.y;
							v.z = x.z - end.z;

							c1 = 2.0f / u.dot(u);
							c2 = 2.0f / v.dot(v);
							c3 = c1 * c2 * u.dot(v);

							for (i = 0; i < 3; i++) {
								for (j = 0; j < 3; j++) {
									float val = -c1 * u.get(i) * u.get(j) - c2 * v.get(i)
											* v.get(j) + c3 * v.get(i) * u.get(j);
									set(i, j, val);
								}
								float val = get(i, i);
								set(i, i, val + 1.0f);
							}
						} else {
							// the most common case, unless "start"="end", or "start"=-"end"
							float hvx, hvz, hvxy, hvxz, hvyz;
							h = 1.0f / (1.0f + e);
							hvx = h * v.x;
							hvz = h * v.z;
							hvxy = hvx * v.y;
							hvxz = hvx * v.z;
							hvyz = hvz * v.y;
							set(0, 0, e + hvx * v.x);
							set(0, 1, hvxy - v.z);
							set(0, 2, hvxz + v.y);

							set(1, 0, hvxy + v.z);
							set(1, 1, e + h * v.y * v.y);
							set(1, 2, hvyz - v.x);

							set(2, 0, hvxz - v.y);
							set(2, 1, hvyz + v.x);
							set(2, 2, e + hvz * v.z);
						}
						return *this;
					}
					
					Matrix3f scale(Vector3f scale){
						float mm00 = this->m00 * scale.x;
						float mm10 = this->m10 * scale.x;
						float mm20 = this->m20 * scale.x;
						float mm01 = this->m01 * scale.y;
						float mm11 = this->m11 * scale.y;
						float mm21 = this->m21 * scale.y;
						float mm02 = this->m02 * scale.z;
						float mm12 = this->m12 * scale.z;
						float mm22 = this->m22 * scale.z;
						return Matrix3f(mm00, mm01, mm02, 
										mm10, mm11, mm12, 
										mm20, mm21, mm22);
					}

					Matrix3f scaleLocal(Vector3f scale){
						this->m00 *= scale.x;
						this->m10 *= scale.x;
						this->m20 *= scale.x;
						this->m01 *= scale.y;
						this->m11 *= scale.y;
						this->m21 *= scale.y;
						this->m02 *= scale.z;
						this->m12 *= scale.z;
						this->m22 *= scale.z;
						return Matrix3f(this->m00, this->m01, this->m02, 
										this->m10, this->m11, this->m12, 
										this->m20, this->m21, this->m22);
					}

					//Matrix4f

					
					
					Matrix4f fromFrame(Vector3f location, Vector3f direction, Vector3f up, Vector3f left){
						// TempVars vars = TempVars.get();
						// try {
							// Vector3f fwdVector = vars.vect1.set(direction);
							// Vector3f leftVector = vars.vect2.set(fwdVector).crossLocal(up);
							// Vector3f upVector = vars.vect3.set(leftVector).crossLocal(fwdVector);

							// m00 = leftVector.x;
							// m01 = leftVector.y;
							// m02 = leftVector.z;
							// m03 = -leftVector.dot(location);

							// m10 = upVector.x;
							// m11 = upVector.y;
							// m12 = upVector.z;
							// m13 = -upVector.dot(location);

							// m20 = -fwdVector.x;
							// m21 = -fwdVector.y;
							// m22 = -fwdVector.z;
							// m23 = fwdVector.dot(location);

							// m30 = 0f;
							// m31 = 0f;
							// m32 = 0f;
							// m33 = 1f;
						// } finally {
							// vars.release();
						// }
						return *this;
					}
					Matrix4f fromFrameLocal(Vector3f location, Vector3f direction, Vector3f up, Vector3f left){
						return *this;
					}
					
					void setTransform(Vector3f position, Vector3f scale, Matrix3f rotMat){
						// Ordering:
						//    1. Scale
						//    2. Rotate
						//    3. Translate

						// Set up final matrix with scale, rotation and translation
						m00 = scale.x * rotMat.m00;
						m01 = scale.y * rotMat.m01;
						m02 = scale.z * rotMat.m02;
						m03 = position.x;
						m10 = scale.x * rotMat.m10;
						m11 = scale.y * rotMat.m11;
						m12 = scale.z * rotMat.m12;
						m13 = position.y;
						m20 = scale.x * rotMat.m20;
						m21 = scale.y * rotMat.m21;
						m22 = scale.z * rotMat.m22;
						m23 = position.z;

						// No projection term
						m30 = 0;
						m31 = 0;
						m32 = 0;
						m33 = 1;
					}
					
					Matrix3f toRotationMatrix(){
						return Matrix3f(m00, m01, m02, m10, m11, m12, m20, m21, m22);
					}
					
					void toRotationMatrix(Matrix3f& mat){
						mat.m00 = m00;
						mat.m01 = m01;
						mat.m02 = m02;
						mat.m10 = m10;
						mat.m11 = m11;
						mat.m12 = m12;
						mat.m20 = m20;
						mat.m21 = m21;
						mat.m22 = m22;
					}
					
					Vector3f toScaleVector(){
						Vector3f vector;
						// float scaleX = (float) Math.sqrt(m00 * m00 + m10 * m10 + m20 * m20);
						// float scaleY = (float) Math.sqrt(m01 * m01 + m11 * m11 + m21 * m21);
						// float scaleZ = (float) Math.sqrt(m02 * m02 + m12 * m12 + m22 * m22);
						// vector.set(scaleX, scaleY, scaleZ);
						return vector;
					}
								
					void fromAngleAxis(float angle, Vector3f axis){
						Vector3f normAxis = axis.normalize();
						fromAngleNormalAxis(angle, normAxis);
					}
					
					void fromAngleNormalAxis(float angle, Vector3f axis){
						// zero();
						// m33 = 1;

						// float fCos = FastMath.cos(angle);
						// float fSin = FastMath.sin(angle);
						// float fOneMinusCos = ((float) 1.0) - fCos;
						// float fX2 = axis.x * axis.x;
						// float fY2 = axis.y * axis.y;
						// float fZ2 = axis.z * axis.z;
						// float fXYM = axis.x * axis.y * fOneMinusCos;
						// float fXZM = axis.x * axis.z * fOneMinusCos;
						// float fYZM = axis.y * axis.z * fOneMinusCos;
						// float fXSin = axis.x * fSin;
						// float fYSin = axis.y * fSin;
						// float fZSin = axis.z * fSin;

						// m00 = fX2 * fOneMinusCos + fCos;
						// m01 = fXYM - fZSin;
						// m02 = fXZM + fYSin;
						// m10 = fXYM + fZSin;
						// m11 = fY2 * fOneMinusCos + fCos;
						// m12 = fYZM - fXSin;
						// m20 = fXZM - fYSin;
						// m21 = fYZM + fXSin;
						// m22 = fZ2 * fOneMinusCos + fCos;
					}
					
					Vector3f mult(Vector3f vec){
						return mult(vec, Vector3f());
					}
					
					Vector3f mult(Vector3f vec, Vector3f store){
						float vx = vec.x, vy = vec.y, vz = vec.z;
						store.x = m00 * vx + m01 * vy + m02 * vz + m03;
						store.y = m10 * vx + m11 * vy + m12 * vz + m13;
						store.z = m20 * vx + m21 * vy + m22 * vz + m23;

						return store;
					}
					
					
					Vector4f mult(Vector4f vec){
						return mult(vec, Vector4f());
					}
					
					Vector4f mult(Vector4f vec, Vector4f store){
						float vx = vec.x, vy = vec.y, vz = vec.z, vw = vec.w;
						store.x = m00 * vx + m01 * vy + m02 * vz + m03 * vw;
						store.y = m10 * vx + m11 * vy + m12 * vz + m13 * vw;
						store.z = m20 * vx + m21 * vy + m22 * vz + m23 * vw;
						store.w = m30 * vx + m31 * vy + m32 * vz + m33 * vw;

						return store;
					}
					
					Vector4f multAcross(Vector4f vec){
						return multAcross(vec, Vector4f());
					}
					
					Vector4f multAcross(Vector4f vec, Vector4f store){
						float vx = vec.x, vy = vec.y, vz = vec.z, vw = vec.w;
						store.x = m00 * vx + m10 * vy + m20 * vz + m30 * vw;
						store.y = m01 * vx + m11 * vy + m21 * vz + m31 * vw;
						store.z = m02 * vx + m12 * vy + m22 * vz + m32 * vw;
						store.w = m03 * vx + m13 * vy + m23 * vz + m33 * vw;

						return store;
					}
					
					Vector3f multNormal(Vector3f vec, Vector3f store){
						float vx = vec.x, vy = vec.y, vz = vec.z;
						store.x = m00 * vx + m01 * vy + m02 * vz;
						store.y = m10 * vx + m11 * vy + m12 * vz;
						store.z = m20 * vx + m21 * vy + m22 * vz;

						return store;
					}
					
					Vector3f multNormalAcross(Vector3f vec, Vector3f store){
						float vx = vec.x, vy = vec.y, vz = vec.z;
						store.x = m00 * vx + m10 * vy + m20 * vz;
						store.y = m01 * vx + m11 * vy + m21 * vz;
						store.z = m02 * vx + m12 * vy + m22 * vz;

						return store;
					}
					
					float multProj(Vector3f vec, Vector3f store){
						float vx = vec.x, vy = vec.y, vz = vec.z;
						store.x = m00 * vx + m01 * vy + m02 * vz + m03;
						store.y = m10 * vx + m11 * vy + m12 * vz + m13;
						store.z = m20 * vx + m21 * vy + m22 * vz + m23;
						return m30 * vx + m31 * vy + m32 * vz + m33;
					}
					
					// Vector3f multMatrixVector(Vector3f vec){
						// Vector3f store;
						// float vx = vec.x, vy = vec.y, vz = vec.z;
						// store.x = m00 * vx + m01 * vy + m02 * vz + m03;
						// store.y = m10 * vx + m11 * vy + m12 * vz + m13;
						// store.z = m20 * vx + m21 * vy + m22 * vz + m23;
						// float w = m30 * vx + m31 * vy + m32 * vz + m33;
						// if(w != 0){
							// store.x /= w;store.y /= w;store.z /= w;
						// }
						// return store;
					// }
					
					Vector3f multMatrixVector(Vector3f vec){
						Vector3f store;
						float vx = vec.x, vy = vec.y, vz = vec.z;
						store.x = m00 * vx + m10 * vy + m20 * vz + m30;
						store.y = m01 * vx + m11 * vy + m21 * vz + m31;
						store.z = m02 * vx + m12 * vy + m22 * vz + m32;
						float w = m03 * vx + m13 * vy + m31 * vz + m33;
						if(w != 0){
							store.x /= w;store.y /= w;store.z /= w;
						}
						return store;
					}
					
					Vector3f multAcross(Vector3f vec, Vector3f store){
						float vx = vec.x, vy = vec.y, vz = vec.z;
						store.x = m00 * vx + m10 * vy + m20 * vz + m30 * 1;
						store.y = m01 * vx + m11 * vy + m21 * vz + m31 * 1;
						store.z = m02 * vx + m12 * vy + m22 * vz + m32 * 1;

						return store;
					}
					
					// Quaternion mult(Quaternion vec, Quaternion store){
						// float x = m00 * vec.x + m10 * vec.y + m20 * vec.z + m30 * vec.w;
						// float y = m01 * vec.x + m11 * vec.y + m21 * vec.z + m31 * vec.w;
						// float z = m02 * vec.x + m12 * vec.y + m22 * vec.z + m32 * vec.w;
						// float w = m03 * vec.x + m13 * vec.y + m23 * vec.z + m33 * vec.w;
						// store.x = x;
						// store.y = y;
						// store.z = z;
						// store.w = w;

						// return store;
					// }
					
					Vector3f toTranslationVector(){
						return Vector3f(m03, m13, m23);
					}
					
					// Quaternion toRotationQuat(){
						// Quaternion quat;
						// quat.fromRotationMatrix(toRotationMatrix());
						// return quat;
					// }
					
					// void toRotationQuat(Quaternion& q){
						// q.fromRotationMatrix(toRotationMatrix());
					// }
					
					void setScale(Vector3f scale){
						// this->setScale(scale.x, scale.y, scale.z);
					}
					
					void setTranslation(Vector3f translation){
						m03 = translation.x;
						m13 = translation.y;
						m23 = translation.z;
					}
					
					void angleRotation(Vector3f angles){
						// float angle;
						// float sr, sp, sy, cr, cp, cy;

						// angle = (angles.z * FastMath.DEG_TO_RAD);
						// sy = FastMath.sin(angle);
						// cy = FastMath.cos(angle);
						// angle = (angles.y * FastMath.DEG_TO_RAD);
						// sp = FastMath.sin(angle);
						// cp = FastMath.cos(angle);
						// angle = (angles.x * FastMath.DEG_TO_RAD);
						// sr = FastMath.sin(angle);
						// cr = FastMath.cos(angle);

						//// matrix = (Z * Y) * X
						// m00 = cp * cy;
						// m10 = cp * sy;
						// m20 = -sp;
						// m01 = sr * sp * cy + cr * -sy;
						// m11 = sr * sp * sy + cr * cy;
						// m21 = sr * cp;
						// m02 = (cr * sp * cy + -sr * -sy);
						// m12 = (cr * sp * sy + -sr * cy);
						// m22 = cr * cp;
						// m03 = 0.0f;
						// m13 = 0.0f;
						// m23 = 0.0f;
					}
					
					// void setRotationQuaternion(Quaternion quat){
						// quat.toRotationMatrix(this);
					// }
					
					void inverseTranslateVect(Vector3f data){
						data.x -= m03;
						data.y -= m13;
						data.z -= m23;
					}
					
					void translateVect(Vector3f& data){
						data.x += m03;
						data.y += m13;
						data.z += m23;
					}
					
					void inverseRotateVect(Vector3f vec){
						float vx = vec.x, vy = vec.y, vz = vec.z;

						vec.x = vx * m00 + vy * m10 + vz * m20;
						vec.y = vx * m01 + vy * m11 + vz * m21;
						vec.z = vx * m02 + vy * m12 + vz * m22;
					}
					
					void rotateVect(Vector3f vec){
						float vx = vec.x, vy = vec.y, vz = vec.z;

						vec.x = vx * m00 + vy * m01 + vz * m02;
						vec.y = vx * m10 + vy * m11 + vz * m12;
						vec.z = vx * m20 + vy * m21 + vz * m22;
					}
					
					void scale(Vector3f scale){
						m00 *= scale.getX();
						m10 *= scale.getX();
						m20 *= scale.getX();
						m30 *= scale.getX();
						m01 *= scale.getY();
						m11 *= scale.getY();
						m21 *= scale.getY();
						m31 *= scale.getY();
						m02 *= scale.getZ();
						m12 *= scale.getZ();
						m22 *= scale.getZ();
						m32 *= scale.getZ();
					}
					
					// void multLocal(Quaternion rotation){
						// Vector3f axis = new Vector3f();
						// float angle = rotation.toAngleAxis(axis);
						// Matrix4f Matrix4f = new Matrix4f();
						// Matrix4f.fromAngleAxis(angle, axis);
						// multLocal(Matrix4f);
					// }

			};

		}

	}

}