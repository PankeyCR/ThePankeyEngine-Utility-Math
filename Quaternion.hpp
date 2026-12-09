
#pragma once

#if defined(__AVR__)
  #include <math.h>
#else
  #include <cmath>
#endif

namespace pankey{

	namespace Utility{

		namespace Math{

			class Quaternion{	
				private:
					
				public:
					const static Quaternion IDENTITY;
					const static Quaternion DIRECTION_Z;
					const static Quaternion ZERO;
				
					float x = 0.0f;
					float y = 0.0f;
					float z = 0.0f;
					float w = 1.0f;
					
					Quaternion(){
						this->x = 0;
						this->y = 0;
						this->z = 0;
						this->w = 1;
					}
					
					Quaternion(const Quaternion& q){
						this->x = q.x;
						this->y = q.y;
						this->z = q.z;
						this->w = q.w;
					}
					
					Quaternion(float x, float y, float z, float w){
						this->x = x;
						this->y = y;
						this->z = z;
						this->w = w;
					}
					
					float getX() const{
						return this->x;
					}

					float getY() const{
						return this->y;
					}

					float getZ() const{
						return this->z;
					}

					float getW() const{
						return this->w;
					}
					
					void set(float x, float y, float z, float w){
						this->x = x;
						this->y = y;
						this->z = z;
						this->w = w;
					}
					
					void set(const Quaternion& q){
						this->x = q.x;
						this->y = q.y;
						this->z = q.z;
						this->w = q.w;
					}
					
					void loadIdentity(){
						this->x = this->y = this->z = 0;
						this->w = 1;
					}
					
					bool isIdentity() const{
						if (this->x == 0 && this->y == 0 && this->z == 0 && this->w == 1) {
							return true;
						} else {
							return false;
						}
					}
					
					void fromAngles(float xAngle, float yAngle, float zAngle){
						float angle;
						float sinY, sinZ, sinX, cosY, cosZ, cosX;
						angle = zAngle * 0.5f;
						sinZ = sin(angle);
						cosZ = cos(angle);
						//sinZ = FastMonkeyMath.sin(angle);
						//cosZ = FastMonkeyMath.cos(angle);
						angle = yAngle * 0.5f;
						sinY = sin(angle);
						cosY = cos(angle);
						angle = xAngle * 0.5f;
						sinX = sin(angle);
						cosX = cos(angle);

						// variables used to reduce multiplication calls.
						float cosYXcosZ = cosY * cosZ;
						float sinYXsinZ = sinY * sinZ;
						float cosYXsinZ = cosY * sinZ;
						float sinYXcosZ = sinY * cosZ;

						this->w = (cosYXcosZ * cosX - sinYXsinZ * sinX);
						this->x = (cosYXcosZ * sinX + sinYXsinZ * cosX);
						this->y = (sinYXcosZ * cosX + cosYXsinZ * sinX);
						this->z = (cosYXsinZ * cosX - sinYXcosZ * sinX);

						this->normalize();
					}

					void fromRotationMatrix(float m00, float m01, float m02,
						float m10, float m11, float m12, float m20, float m21, float m22){
						// first normalize the forward (F), up (U) and side (S) vectors of the rotation matrix
						// so that the scale does not affect the rotation
						float lengthSquared = m00 * m00 + m10 * m10 + m20 * m20;
						if (lengthSquared != 1.0f && lengthSquared != 0.0f) {
							lengthSquared = 1.0f / sqrt(lengthSquared);
							m00 *= lengthSquared;
							m10 *= lengthSquared;
							m20 *= lengthSquared;
						}
						lengthSquared = m01 * m01 + m11 * m11 + m21 * m21;
						if (lengthSquared != 1.0f && lengthSquared != 0.0f) {
							lengthSquared = 1.0f / sqrt(lengthSquared);
							m01 *= lengthSquared;
							m11 *= lengthSquared;
							m21 *= lengthSquared;
						}
						lengthSquared = m02 * m02 + m12 * m12 + m22 * m22;
						if (lengthSquared != 1.0f && lengthSquared != 0.0f) {
							lengthSquared = 1.0f / sqrt(lengthSquared);
							m02 *= lengthSquared;
							m12 *= lengthSquared;
							m22 *= lengthSquared;
						}

						// Use the Graphics Gems code, from 
						// ftp://ftp.cis.upenn.edu/pub/graphics/shoemake/quatut.ps.Z
						// *NOT* the "Matrix and Quaternions FAQ", which has errors!

						// the trace is the sum of the diagonal elements; see
						// http://mathworld.wolfram.com/MatrixTrace.hpptml
						float t = m00 + m11 + m22;

						// we protect the division by s by ensuring that s>=1
						if (t >= 0) { // |w| >= .5
							float s = sqrt(t + 1); // |s|>=1 ...
							this->w = 0.5f * s;
							s = 0.5f / s;                 // so this division isn't bad
							this->x = (m21 - m12) * s;
							this->y = (m02 - m20) * s;
							this->z = (m10 - m01) * s;
						} else if ((m00 > m11) && (m00 > m22)) {
							float s = sqrt(1.0f + m00 - m11 - m22); // |s|>=1
							this->x = s * 0.5f; // |x| >= .5
							s = 0.5f / s;
							this->y = (m10 + m01) * s;
							this->z = (m02 + m20) * s;
							this->w = (m21 - m12) * s;
						} else if (m11 > m22) {
							float s = sqrt(1.0f + m11 - m00 - m22); // |s|>=1
							this->y = s * 0.5f; // |y| >= .5
							s = 0.5f / s;
							this->x = (m10 + m01) * s;
							this->z = (m21 + m12) * s;
							this->w = (m02 - m20) * s;
						} else {
							float s = sqrt(1.0f + m22 - m00 - m11); // |s|>=1
							this->z = s * 0.5f; // |z| >= .5
							s = 0.5f / s;
							this->x = (m02 + m20) * s;
							this->y = (m21 + m12) * s;
							this->w = (m10 - m01) * s;
						}
					}
					
					float toAngleAxis() const{
						float sqrLength = this->x * this->x + this->y * this->y + this->z * this->z;
						float angle;
						if (sqrLength == 0.0f) {
							angle = 0.0f;
						} else {
							angle = (2.0f * acos(w));
						}

						return angle;
					}
					
					void slerp(Quaternion q1, Quaternion q2, float t){
						// Create a local Quaternion to store the interpolated Quaternion
						if (q1.x == q2.x && q1.y == q2.y && q1.z == q2.z && q1.w == q2.w) {
							this->set(q1);
							return;
						}

						float result = (q1.x * q2.x) + (q1.y * q2.y) + (q1.z * q2.z)
								+ (q1.w * q2.w);

						if (result < 0.0f) {
							// Negate the second Quaternion and the result of the dot product
							q2.x = -q2.x;
							q2.y = -q2.y;
							q2.z = -q2.z;
							q2.w = -q2.w;
							result = -result;
						}

						// Set the first and second scale for the interpolation
						float scale0 = 1 - t;
						float scale1 = t;

						// Check if the angle between the 2 Quaternions was big enough to
						// warrant such calculations
						if ((1 - result) > 0.1f) {// Get the angle between the 2 Quaternions,
							// and then store the sin() of that angle
							float theta = acos(result);
							float invSinTheta = 1.0f / sin(theta);

							// Calculate the scale for q1 and q2, according to the angle and
							// its sine
							scale0 = sin((1 - t) * theta) * invSinTheta;
							scale1 = sin((t * theta)) * invSinTheta;
						}

						// Calculate the x, y, z and w values for the Quaternion by using a
						// special
						// form of linear interpolation for Quaternions.
						this->x = (scale0 * q1.x) + (scale1 * q2.x);
						this->y = (scale0 * q1.y) + (scale1 * q2.y);
						this->z = (scale0 * q1.z) + (scale1 * q2.z);
						this->w = (scale0 * q1.w) + (scale1 * q2.w);
					}
					
					void slerp(Quaternion q2, float changeAmnt){
						if (this->x == q2.x && this->y == q2.y && this->z == q2.z
								&& this->w == q2.w) {
							return;
						}

						float result = (this->x * q2.x) + (this->y * q2.y) + (this->z * q2.z)
								+ (this->w * q2.w);

						if (result < 0.0f) {
							// Negate the second Quaternion and the result of the dot product
							q2.x = -q2.x;
							q2.y = -q2.y;
							q2.z = -q2.z;
							q2.w = -q2.w;
							result = -result;
						}

						// Set the first and second scale for the interpolation
						float scale0 = 1 - changeAmnt;
						float scale1 = changeAmnt;

						// Check if the angle between the 2 Quaternions was big enough to
						// warrant such calculations
						if ((1 - result) > 0.1f) {
							// Get the angle between the 2 Quaternions, and then store the sin()
							// of that angle
							float theta = acos(result);
							float invSinTheta = 1.0f / sin(theta);

							// Calculate the scale for q1 and q2, according to the angle and
							// its sine
							scale0 = sin((1 - changeAmnt) * theta) * invSinTheta;
							scale1 = sin((changeAmnt * theta)) * invSinTheta;
						}

						// Calculate the x, y, z and w values for the Quaternion by using a
						// special
						// form of linear interpolation for Quaternions.
						this->x = (scale0 * this->x) + (scale1 * q2.x);
						this->y = (scale0 * this->y) + (scale1 * q2.y);
						this->z = (scale0 * this->z) + (scale1 * q2.z);
						this->w = (scale0 * this->w) + (scale1 * q2.w);
					}
					
					void nlerp(Quaternion q2, float blend){
						float d = dot(q2);
						float blendI = 1.0f - blend;
						if (d < 0.0f) {
							this->x = blendI * this->x - blend * q2.x;
							this->y = blendI * this->y - blend * q2.y;
							this->z = blendI * this->z - blend * q2.z;
							this->w = blendI * this->w - blend * q2.w;
						} else {
							this->x = blendI * this->x + blend * q2.x;
							this->y = blendI * this->y + blend * q2.y;
							this->z = blendI * this->z + blend * q2.z;
							this->w = blendI * this->w + blend * q2.w;
						}
						this->normalize();
					}
					
					void add(Quaternion q){
						this->x += q.x;
						this->y += q.y;
						this->z += q.z;
						this->w += q.w;
					}
					
					void add(float qx, float qy, float qz, float qw){
						this->x += qx;
						this->y += qy;
						this->z += qz;
						this->w += qw;
					}
					
					void subtract(Quaternion q){
						this->x -= q.x;
						this->y -= q.y;
						this->z -= q.z;
						this->w -= q.w;
					}
					
					void subtract(float qx, float qy, float qz, float qw){
						this->x -= qx;
						this->y -= qy;
						this->z -= qz;
						this->w -= qw;
					}
					
					void mult(Quaternion q){
						float x1 = this->x * q.w + this->y * q.z - this->z * q.y + this->w * q.x;
						float y1 = -this->x * q.z + this->y * q.w + this->z * q.x + this->w * q.y;
						float z1 = this->x * q.y - this->y * q.x + this->z * q.w + this->w * q.z;
						this->w = -this->x * q.x - this->y * q.y - this->z * q.z + this->w * q.w;
						this->x = x1;
						this->y = y1;
						this->z = z1;
					}

					void mult(float qx, float qy, float qz, float qw){
						float x1 = this->x * qw + this->y * qz - this->z * qy + this->w * qx;
						float y1 = -this->x * qz + this->y * qw + this->z * qx + this->w * qy;
						float z1 = this->x * qy - this->y * qx + this->z * qw + this->w * qz;
						this->w = -this->x * qx - this->y * qy - this->z * qz + this->w * qw;
						this->x = x1;
						this->y = y1;
						this->z = z1;
					}
					
					void multLocal(float scalar){
						this->w *= scalar;
						this->x *= scalar;
						this->y *= scalar;
						this->z *= scalar;
					}
					
					float dot(Quaternion q){
						return this->w * q.w + this->x * q.x + this->y * q.y + this->z * q.z;
					}
					
					float norm(){
						return this->w * this->w + this->x * this->x + this->y * this->y + this->z * this->z;
					}

					void normalize(){
						float n = 1/sqrt(norm());
						this->x *= n;
						this->y *= n;
						this->z *= n;
						this->w *= n;
					}
					
					void inverse(){
						float nor = this->norm();
						if (nor > 0.0) {
							float invNorm = 1.0f / nor;
							this->x *= -invNorm;
							this->y *= -invNorm;
							this->z *= -invNorm;
							this->w *= invNorm;
						}
					}
					
					void negate(){
						this->x *= -1;
						this->y *= -1;
						this->z *= -1;
						this->w *= -1;
					}
					
					bool isSimilar(Quaternion other, float epsilon){
						// if (abs(other.x - x) > epsilon)) {
						//if (Float.compare(Math.abs(other.x - x), epsilon) > 0) {
							// return false;
						// }
						// if (Float.compare(Math.abs(other.y - y), epsilon) > 0) {
							// return false;
						// }
						// if (Float.compare(Math.abs(other.z - z), epsilon) > 0) {
							// return false;
						// }
						// if (Float.compare(Math.abs(other.w - w), epsilon) > 0) {
							// return false;
						// }
						return true;
					}
					
					void operator=(const Quaternion& q){
						this->x = q.x;
						this->y = q.y;
						this->z = q.z;
						this->w = q.w;
					}
					
					Quaternion operator=(const float a[4]){
						this->x = a[0];
						this->y = a[1];
						this->z = a[2];
						this->w = a[3];
						return Quaternion(this->x, this->y, this->z, this->w);
					}
					
					Quaternion operator=(const int& a){
						this->x = (float)a;
						this->y = (float)a;
						this->z = (float)a;
						this->w = (float)a;
						return Quaternion(this->x, this->y, this->z, this->w);
					}
					
					bool operator==(const Quaternion& a){
						if(this->x == a.x && this->y == a.y && this->z == a.z && this->w == a.w){
						return true;
						}
						return false;
					}
					
					bool operator!=(const Quaternion& a){
						if(this->x != a.x && this->y != a.y && this->z != a.z && this->w != a.w){
							return true;
						}
						return false;
					}
					
					Quaternion operator+(const Quaternion& a){
						return Quaternion(this->x+ a.x ,this->y + a.y ,this->z + a.z ,this->w + a.w);
					}
					
					Quaternion operator+(const float a[4]){
						return Quaternion(this->x+a[0] ,this->y+a[1] ,this->z + a[2] ,this->w + a[3]);
					}
					
					Quaternion operator-(const Quaternion& a){
						return Quaternion(this->x- a.x ,this->y - a.y ,this->z - a.z ,this->w - a.w);
					}
					
					Quaternion operator-(const float a[4]){
						return Quaternion(this->x-a[0] ,this->y-a[1] ,this->z - a[2] ,this->w - a[3]);
					}
					
					Quaternion operator*(const Quaternion& a){
						float xx = this->x * a.w + this->y * a.z - this->z * a.y + this->w * a.x;
						float xy = -this->x * a.z + this->y * a.w  + this->z * a.x + this->w * a.y;
						float xz = this->x * a.y - this->y * a.x + this->z * a.w  + this->w * a.z;
						float xw = -this->x * a.x - this->y * a.y - this->z * a.z + this->w * a.w ;
						return Quaternion(xx, xy, xz, xw);
					}
					
					Quaternion operator*(const float a[4]){
						float xx = this->x * a[3] + this->y * a[2] - this->z * a[1] + this->w * a[0];
						float xy = -this->x * a[2] + this->y * a[3] + this->z * a[0] + this->w * a[1];
						float xz = this->x * a[1] - this->y * a[0] + this->z * a[3] + this->w * a[2];
						float xw = -this->x * a[0] - this->y * a[1] - this->z * a[2] + this->w * a[3];
						return Quaternion(xx, xy, xz, xw);
					}
					
					// Quaternion Quaternion::operator/(const Quaternion& a) {
						// return Quaternion(this->x/ a.x ,this->y / a.y ,this->z / a.z ,this->w / a.w);
					// }
					// Quaternion Quaternion::operator/(const float a[4]) {
						// return Quaternion(this->x/ a[0] ,this->y/ a[1] ,this->z / a[2] ,this->w / a[3]);
					// }
					// Quaternion operator/(const Quaternion& a);
					// Quaternion operator/(const float [4]);
					Quaternion operator/(const int a){
						return Quaternion(this->x/ a ,this->y/ a ,this->z / a ,this->w / a);
					}
					
					
					Quaternion operator+=(const Quaternion& a){
						this->x += a.x;
						this->y += a.y;
						this->z += a.z;
						this->w += a.w;
						return Quaternion(this->x, this->y, this->z, this->w);
					}
					
					Quaternion operator+=(const float a[4]){
						this->x += a[0];
						this->y += a[1];
						this->z += a[2];
						this->w += a[3];
						return Quaternion(this->x, this->y, this->z, this->w);
					}
					
					Quaternion operator-=(const Quaternion& a){
						this->x -= a.x;
						this->y -= a.y;
						this->z -= a.z;
						this->w -= a.w;
						return Quaternion(this->x, this->y, this->z, this->w);
					}
					
					Quaternion operator-=(const float a[4]){
						this->x -= a[0];
						this->y -= a[1];
						this->z -= a[2];
						this->w -= a[3];
						return Quaternion(this->x, this->y, this->z, this->w);
					}
					
					Quaternion operator*=(const Quaternion& q){
						float x1 = this->x * q.w + this->y * q.z - this->z * q.y + this->w * q.x;
						float y1 = -this->x * q.z + this->y * q.w + this->z * q.x + this->w * q.y;
						float z1 = this->x * q.y - this->y * q.x + this->z * q.w + this->w * q.z;
						this->w = -this->x * q.x - this->y * q.y - this->z * q.z + this->w * q.w;
						this->x = x1;
						this->y = y1;
						this->z = z1;
						return Quaternion(this->x, this->y, this->z, this->w);
					}
					
					Quaternion operator*=(const float a[4]){
						float x1 = this->x * a[3] + this->y * a[2] - this->z * a[1] + this->w * a[0];
						float y1 = -this->x * a[2] + this->y * a[3] + this->z * a[0] + this->w * a[1];
						float z1 = this->x * a[1] - this->y *a[0] + this->z * a[3] + this->w * a[2];
						this->w = -this->x * a[0] - this->y * a[1] - this->z * a[2] + this->w * a[3];
						this->x = x1;
						this->y = y1;
						this->z = z1;
						return Quaternion(this->x, this->y, this->z, this->w);
					}
					// Quaternion Quaternion::operator/=(const Quaternion& a) {
						// this->x /= a.x;
						// this->y /= a.y;
						// this->z /= a.z;
						// this->w /= a.w;
						// return Quaternion(this->x, this->y, this->z, this->w);
					// }
					// Quaternion Quaternion::operator/=(const float a[4]) {
						// this->x /= a;
						// this->y /= a;
						// this->z /= a;
						// this->w /= a;
						// return Quaternion(this->x, this->y, this->z, this->w);
					// }
					// Quaternion operator/=(const Quaternion& a);
					// Quaternion operator/=(const float [4]);
			};

			const Quaternion Quaternion::IDENTITY = Quaternion();
			const Quaternion Quaternion::DIRECTION_Z = Quaternion();
			const Quaternion Quaternion::ZERO = Quaternion(0, 0, 0, 0);

		}

	}

}