
#pragma once

#if defined(__AVR__)
  #include <math.h>
#else
  #include <cmath>
#endif

namespace pankey{

	namespace Utility{

		namespace Math{

			class Vector3f{
				public:
					const static Vector3f ZERO;
					const static Vector3f UNIT_X;
					const static Vector3f UNIT_Y;
					const static Vector3f UNIT_Z;
					const static Vector3f UNIT_XYZ;
					const static Vector3f POSITIVE_INFINITY;
					const static Vector3f NEGATIVE_INFINITY;

					float x;
					float y;
					float z;

					Vector3f(){
						x = 0;
						y = 0;
						z = 0;
					}

					Vector3f(const Vector3f& v){
						x = v.x;
						y = v.y;
						z = v.z;
					}

					Vector3f(float nx, float ny, float nz){
						x = nx;
						y = ny;
						z = nz;
					}

					void set(float xx, float yy, float zz){
						this->x = xx;
						this->y = yy;
						this->z = zz;
					}

					void set(const Vector3f& a_vect){
						this->x = a_vect.x;
						this->y = a_vect.y;
						this->z = a_vect.z;
					}

					void add(float r){
						this->x += r;
						this->y += r;
						this->z += r;
					}

					void add(const Vector3f& r,const Vector3f& a){
						this->x += ( r.getX() + a.getX() );
						this->y += ( r.getY() + a.getY() );
						this->z += ( r.getZ() + a.getZ() );
					}

					void add(const Vector3f& r){
						this->x += r.getX();
						this->y += r.getY();
						this->z += r.getZ();
					}

					void add(float xx,float yy,float zz){
						this->x += xx;
						this->y += yy;
						this->z += zz;
					}

					void scaleAdd(float scalar, const Vector3f& add) {
						this->x = this->x * scalar + add.x;
						this->y = this->y * scalar + add.y;
						this->z = this->z * scalar + add.z;
					}

					void scaleAdd(float scalar, const Vector3f& mult, const Vector3f& add) {
						this->x = mult.x * scalar + add.x;
						this->y = mult.y * scalar + add.y;
						this->z = mult.z * scalar + add.z;
					}

					float dot(const Vector3f& r) const{
						return this->x * r.getX() + this->y * r.getY() + this->z * r.getZ();
					}

					void cross(const Vector3f& v) {
						cross(v.x, v.y, v.z);
					}

					void cross(float otherX, float otherY, float otherZ) {
						float tempx = ( y * otherZ ) - ( z * otherY );
						float tempy = ( z * otherX ) - ( x * otherZ );
						this->z = (x * otherY) - (y * otherX);
						this->x = tempx;
						this->y = tempy;
					}

					void project(const Vector3f& other){
						float n = this->dot(other); // A . B
						float d = other.lengthSquared(); // |B|^2
						this->set(other);
						this->mult(n/d);
					}

					bool isUnitVector() const{
						float len = length();
						return 0.99f < len && len < 1.01f;
					}

					float length() const{
						return (float)sqrt(this->x * this->x + this->y * this->y + this->z * this->z);
					}

					float lengthSquared() const{
						return this->x * this->x + this->y * this->y + this->z * this->z;
					}

					float distanceSquared(const Vector3f& v) const{
						double dx = this->x - v.x;
						double dy = this->y - v.y;
						double dz = this->z - v.z;
						return (float) (dx * dx + dy * dy + dz * dz);
					}

					float distanceSquared(float xx, float yy, float zz) const{
						double dx = this->x - xx;
						double dy = this->y - yy;
						double dz = this->z - zz;
						return (float) (dx * dx + dy * dy + dz * dz);
					}

					float distance(const Vector3f& v) const{
						return (float)sqrt(distanceSquared(v));
					}

					float distance(float xx, float yy, float zz) const{
						return (float)sqrt(distanceSquared(xx, yy, zz));
					}

					void mult(float scalar) {
						this->x *= scalar;
						this->y *= scalar;
						this->z *= scalar;
					}

					void mult(const Vector3f& vec) {
						this->x *= vec.x;
						this->y *= vec.y;
						this->z *= vec.z;
					}

					void mult(float xx, float yy, float zz) {
						this->x *= xx;
						this->y *= yy;
						this->z *= zz;
					}

					void divide(float scalar) {
						scalar = 1.00f/scalar;
						this->x *= scalar;
						this->y *= scalar;
						this->z *= scalar;
					}

					void divide(const Vector3f& scalar) {
						this->x /= scalar.x;
						this->y /= scalar.y;
						this->z /= scalar.z;
					}

					void divide(float xx, float yy, float zz) {
						this->x /= xx;
						this->y /= yy;
						this->z /= zz;
					}

					void negate() {
						this->x = -this->x;
						this->y = -this->y;
						this->z = -this->z;
					}

					void subtract(float scalar) {
						this->x -= scalar;
						this->y -= scalar;
						this->z -= scalar;
					}

					void subtract(const Vector3f& vec) {
						this->x -= vec.x;
						this->y -= vec.y;
						this->z -= vec.z;
					}

					void subtract(float subtractX, float subtractY, float subtractZ) {
						this->x -= subtractX;
						this->y -= subtractY;
						this->z -= subtractZ;
					}

					void normalize() {
						// NOTE: this implementation is more optimized
						// than the old jme normalize as this method
						// is commonly used.
						float length = x * x + y * y + z * z;
						if (length != 1.0f && length != 0.0f){
							length = 1.0f / (float)sqrt(length);
							this->x *= length;
							this->y *= length;
							this->z *= length;
						}
					}

					void max(const Vector3f& other){
						this->x = other.x > x ? other.x : this->x;
						this->y = other.y > y ? other.y : this->y;
						this->z = other.z > z ? other.z : this->z;
					}

					void min(const Vector3f& other){
						this->x = other.x < x ? other.x : this->x;
						this->y = other.y < y ? other.y : this->y;
						this->z = other.z < z ? other.z : this->z;
					}

					void zero() {
						this->x = this->y = this->z = 0;
					}

					float angleBetween(const Vector3f& otherVector) const{
						float dotProduct = dot(otherVector);
						//float angle = 0.00f;
						float angle = acos(dotProduct);
					//  float angle = aMath::arccos(dotProduct);//////
						return angle;
					}

					void interpolate(const Vector3f& finalVec, float changeAmnt) {
						this->x=(1-changeAmnt)*this->x + changeAmnt*finalVec.x;
						this->y=(1-changeAmnt)*this->y + changeAmnt*finalVec.y;
						this->z=(1-changeAmnt)*this->z + changeAmnt*finalVec.z;
					}

					void interpolate(const Vector3f& beginVec, const Vector3f& finalVec, float changeAmnt) {
						this->x=(1-changeAmnt)*beginVec.x + changeAmnt*finalVec.x;
						this->y=(1-changeAmnt)*beginVec.y + changeAmnt*finalVec.y;
						this->z=(1-changeAmnt)*beginVec.z + changeAmnt*finalVec.z;
					}

					bool isValidVector(const Vector3f& vector) {
					//  if (Float.isNaN(vector->x) ||
					//      Float.isNaN(vector->y) ||
					//      Float.isNaN(vector->z)) return false;
					//  if (Float.isInfinite(vector->x) ||
					//      Float.isInfinite(vector->y) ||
					//      Float.isInfinite(vector->z)) return false;
					return true;
					}

					void generateOrthonormalBasis(Vector3f& u, Vector3f& v, Vector3f& w) {
						w.normalize();
						generateComplementBasis(u, v, w);
					}

					void generateComplementBasis(Vector3f& u, Vector3f& v, Vector3f& w) {
						float fInvLength;

						if (abs(w.x) >= abs(w.y)) {
							// w.x or w.z is the largest magnitude component, swap them
							fInvLength = 0;
					//     fInvLength = aMath::invSqrt(w->x * w->x + w->z * w->z);
					//       fInvLength = aMath::invSqrt(w->x * w->x + w->z * w->z);/////////////////////////////
							u.x = -w.z * fInvLength;
							u.y = 0.0f;
							u.z = +w.x * fInvLength;
							v.x = w.y * u.z;
							v.y = w.z * u.x - w.x * u.z;
							v.z = -w.y * u.x;
						} else {
							// w.y or w.z is the largest magnitude component, swap them
							fInvLength = 0;
					//       fInvLength = aMath::invSqrt(w->y * w->y + w->z * w->z);
				//         fInvLength = aMath::invSqrt(w->y * w->y + w->z * w->z);////////////////////////////////////
							u.x = 0.0f;
							u.y = +w.z * fInvLength;
							u.z = -w.y * fInvLength;
							v.x = w.y * u.z - w.z * u.y;
							v.y = -w.x * u.z;
							v.z = w.x * u.y;
						}
					}

					float getX() const{
						return this->x;
					}

					void setX(float xx){
						this->x = xx;
					}

					float getY() const{
						return this->y;
					}

					void setY(float yy){
						this->y = yy;
					}

					float getZ() const{
						return this->z;
					}

					void setZ(float zz){
						this->z = zz;
					}

					float get(int index) {
						switch (index) {
							case 0:
								return this->x;
							case 1:
								return this->y;
							case 2:
								return this->z;
						}
						return 0;
					}

				void set(int index, float value) {
						switch (index) {
							case 0:
								this->x = value;
								return;
							case 1:
								this->y = value;
								return;
							case 2:
								this->z = value;
								return;
						}
					}

					void rotate(Vector3f axis, float angle) {
						float lenSq = axis.lengthSquared();
						if (lenSq == 0.0f) {
							return;
						}
						if (lenSq != 1.0f) {
							axis.divide(sqrtf(lenSq)); // normalize local copy of axis
						}

						float cosA = cosf(angle);
						float sinA = sinf(angle);
						float oneMinusCos = 1.0f - cosA;

						// v * cos(angle)
						Vector3f term1(x * cosA, y * cosA, z * cosA);

						// (axis x v) * sin(angle)
						Vector3f crossVec(axis.y * z - axis.z * y,
										axis.z * x - axis.x * z,
										axis.x * y - axis.y * x);
						Vector3f term2(crossVec.x * sinA, crossVec.y * sinA, crossVec.z * sinA);

						// axis * (axis . v) * (1 - cos(angle))
						float dotVal = axis.x * x + axis.y * y + axis.z * z;
						float factor = dotVal * oneMinusCos;
						Vector3f term3(axis.x * factor, axis.y * factor, axis.z * factor);

						this->x = term1.x + term2.x + term3.x;
						this->y = term1.y + term2.y + term3.y;
						this->z = term1.z + term2.z + term3.z;
					}

					void rotateX(float angle){
						this->rotate(Vector3f(1,0,0), angle);
					}

					void rotateY(float angle){
						this->rotate(Vector3f(0,1,0), angle);
					}

					void rotateZ(float angle){
						this->rotate(Vector3f(0,0,1), angle);
					}

					void operator=(const Vector3f& a) {
						this->x = a.x;
						this->y = a.y;
						this->z = a.z;
					}

					Vector3f operator=(const float& a) {
						this->x = a;
						this->y = a;
						this->z = a;
						return *this;
					}

					Vector3f operator=(const int& a) {
						this->x = (float)a;
						this->y = (float)a;
						this->z = (float)a;
						return *this;
					}

					Vector3f operator=(const double& a) {
						this->x = (float)a;
						this->y = (float)a;
						this->z = (float)a;
						return *this;
					}

					bool operator==(const Vector3f& a) {
						return  ((a.x == this->x) && (a.y == this->y) && (a.z == this->z));
					}

					bool operator!=(const Vector3f& a) {
						return  ((a.x != this->x) && (a.y != this->y) && (a.z != this->z));
					}

					Vector3f operator+(const Vector3f& a) {
						return Vector3f(this->x + a.x, this->y+ a.y, this->z+ a.z);
					}

					Vector3f operator+(const float& a) {
						return Vector3f(this->x + a, this->y+ a, this->z+ a);
					}

					Vector3f operator+(const int& a) {
						return Vector3f(this->x + (float)a, this->y+ (float)a, this->z+ (float)a);
					}

					Vector3f operator+(const double& a) {
						return Vector3f(this->x + (float)a, this->y+ (float)a, this->z+ (float)a);
					}

					Vector3f operator-(const Vector3f& a) {
						return Vector3f(this->x - a.x, this->y - a.y, this->z - a.z);
					}

					Vector3f operator-(const float& a) {
						return Vector3f(this->x - a, this->y - a, this->z - a);
					}

					Vector3f operator-(const int& a) {
						return Vector3f(this->x - (float)a, this->y - (float)a, this->z - (float)a);
					}

					Vector3f operator-(const double& a) {
						return Vector3f(this->x - (float)a, this->y - (float)a, this->z - (float)a);
					}

					Vector3f operator*(const Vector3f& a) {
						return Vector3f(this->x * a.x, this->y * a.y, this->z * a.z);
					}

					Vector3f operator*(const float& a) {
						return Vector3f(this->x * a, this->y * a, this->z * a);
					}

					Vector3f operator*(const int& a) {
						return Vector3f(this->x * (float)a, this->y * (float)a, this->z * (float)a);
					}

					Vector3f operator*(const double& a) {
						return Vector3f(this->x * (float)a, this->y * (float)a, this->z * (float)a);
					}

					Vector3f operator/(const Vector3f& a) {
						return Vector3f(this->x / a.x, this->y / a.y, this->z / a.z);
					}

					Vector3f operator/(const float& a) {
						return Vector3f(this->x / a, this->y / a, this->z / a);
					}

					Vector3f operator/(const int& a) {
						return Vector3f(this->x / (float)a, this->y / (float)a, this->z / (float)a);
					}

					Vector3f operator/(const double& a) {
						return Vector3f(this->x / (float)a, this->y / (float)a, this->z / (float)a);
					}
					
					Vector3f operator+=(const Vector3f& a) {
						this->x += a.x;
						this->y += a.y;
						this->z += a.z;
						return *this;
					}

					Vector3f operator+=(const float& a) {
						this->x += a;
						this->y += a;
						this->z += a;
						return *this;
					}

					Vector3f operator+=(const int& a) {
						this->x += (float)a;
						this->y += (float)a;
						this->z += (float)a;
						return *this;
					}

					Vector3f operator+=(const double& a) {
						this->x += (float)a;
						this->y += (float)a;
						this->z += (float)a;
						return *this;
					}

					Vector3f operator-=(const Vector3f& a) {
						this->x -= a.x;
						this->y -= a.y;
						this->z -= a.z;
						return *this;
					}

					Vector3f operator-=(const float& a) {
						this->x -= a;
						this->y -= a;
						this->z -= a;
						return *this;
					}

					Vector3f operator-=(const int& a) {
						this->x -= (float)a;
						this->y -= (float)a;
						this->z -= (float)a;
						return *this;
					}

					Vector3f operator-=(const double& a) {
						this->x -= (float)a;
						this->y -= (float)a;
						this->z -= (float)a;
						return *this;
					}

					Vector3f operator*=(const Vector3f& a) {
						this->x *= a.x;
						this->y *= a.y;
						this->z *= a.z;
						return *this;
					}

					Vector3f operator*=(const float& a) {
						this->x *= a;
						this->y *= a;
						this->z *= a;
						return *this;
					}

					Vector3f operator*=(const int& a) {
						this->x *= (float)a;
						this->y *= (float)a;
						this->z *= (float)a;
						return *this;
					}

					Vector3f operator*=(const double& a) {
						this->x *= (float)a;
						this->y *= (float)a;
						this->z *= (float)a;
						return *this;
					}

					Vector3f operator/=(const Vector3f& a) {
						this->x /= a.x;
						this->y /= a.y;
						this->z /= a.z;
						return *this;
					}

					Vector3f operator/=(const float& a) {
						this->x /= a;
						this->y /= a;
						this->z /= a;
						return *this;
					}

					Vector3f operator/=(const int& a) {
						this->x /= (float)a;
						this->y /= (float)a;
						this->z /= (float)a;
						return *this;
					}

					Vector3f operator/=(const double& a) {
						this->x /= (float)a;
						this->y /= (float)a;
						this->z /= (float)a;
						return *this;
					}
			};

			const Vector3f Vector3f::ZERO = Vector3f(0,0,0);
			const Vector3f Vector3f::UNIT_X = Vector3f(1,0,0);
			const Vector3f Vector3f::UNIT_Y = Vector3f(0,1,0);
			const Vector3f Vector3f::UNIT_Z = Vector3f(0,0,1);
			const Vector3f Vector3f::UNIT_XYZ = Vector3f(1,1,1);
			const Vector3f Vector3f::POSITIVE_INFINITY = Vector3f(1000,1000,1000);
			const Vector3f Vector3f::NEGATIVE_INFINITY = Vector3f(1000,1000,1000);

		}

	}

}

