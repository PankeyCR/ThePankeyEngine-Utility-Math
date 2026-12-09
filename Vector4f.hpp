
#pragma once

#if defined(__AVR__)
  #include <math.h>
#else
  #include <cmath>
#endif

namespace pankey{

	namespace Support{

		namespace Math{

			class Vector4f{
				private:
				
				public:
					float x;
					float y; 
					float z;
					float w;
					
					const static Vector4f ZERO;
				//	const static Vector4f NAN;
					const static Vector4f UNIT_X;
					const static Vector4f UNIT_Y;
					const static Vector4f UNIT_Z;
					const static Vector4f UNIT_W;
					const static Vector4f UNIT_XYZW;
				
					Vector4f(){
						this->x = this->y = this->z = this->w = 0;
					}
					
					Vector4f(const Vector4f& vec){
						this->x = vec.x;
						this->y = vec.y;
						this->z = vec.z;
						this->w = vec.w;
					}
					
					Vector4f(float xx, float yy, float zz, float ww){
						this->x = xx;
						this->y = yy;
						this->z = zz;
						this->w = ww;
					}
					
					void set(float xx, float yy, float zz, float ww){
						this->x = xx;
						this->y = yy;
						this->z = zz;
						this->w = ww;
					}
					
					void set(const Vector4f& vect){
						this->x = vect.x;
						this->y = vect.y;
						this->z = vect.z;
						this->w = vect.w;
					}
					
					void add(const Vector4f& vec){
						this->x += vec.x;
						this->y += vec.y;
						this->z += vec.z;
						this->w += vec.w;
					}
					
					void add(float addX, float addY, float addZ, float addW){
						this->x += addX;
						this->y += addY;
						this->z += addZ;
						this->w += addW;
					}
					
					void scaleAdd(float scalar, const Vector4f& add){
						this->x = this->x * scalar + add.x;
						this->y = this->y * scalar + add.y;
						this->z = this->z * scalar + add.z;
						this->w = this->w * scalar + add.w;
					}
					
					void scaleAdd(float scalar, const Vector4f& mult, const Vector4f& add){
						this->x = mult.x * scalar + add.x;
						this->y = mult.y * scalar + add.y;
						this->z = mult.z * scalar + add.z;
						this->w = mult.w * scalar + add.w;
					}
					
					float dot(const Vector4f& vec) const{
						return this->x * vec.x + this->y * vec.y + this->z * vec.z + this->w * vec.w;
					}
					
					Vector4f project(const Vector4f& other) const{
						float n = this->dot(other); // A . B
						float d = other.lengthSquared(); // |B|^2
						Vector4f v = Vector4f(other);
						v.mult(n/d);
						return v;
					}
					
					bool isUnitVector() const{
						float len = this->length();
						return 0.99f < len && len < 1.01f;
					}
					
					float length() const{
						return sqrt(lengthSquared());
					}
					
					float lengthSquared() const{
						return this->x * this->x + this->y * this->y + this->z * this->z + this->w * this->w;
					}
					
					float distanceSquared(const Vector4f& v) const{
						double dx = this->x - v.x;
						double dy = this->y - v.y;
						double dz = this->z - v.z;
						double dw = this->w - v.w;
						return (float) (dx * dx + dy * dy + dz * dz + dw * dw);
					}
					
					float distance(const Vector4f& v) const{
						return sqrt(distanceSquared(v));
					}
					
					void mult(float scalar){
						this->x *= scalar;
						this->y *= scalar;
						this->z *= scalar;
						this->w *= scalar;
					}
					
					void mult(const Vector4f& vec){
						x *= vec.x;
						y *= vec.y;
						z *= vec.z;
						w *= vec.w;
					}

					void mult(float xx, float xy, float xz, float xw){
						this->x *= xx;
						this->y *= xy;
						this->z *= xz;
						this->w *= xw;
					}
					
					void divide(float scalar){
						scalar = 1.0f/scalar;
						this->x *= scalar;
						this->y *= scalar;
						this->z *= scalar;
						this->w *= scalar;
					}
					
					void divide(const Vector4f& scalar){
						this->x /= scalar.x;
						this->y /= scalar.y;
						this->z /= scalar.z;
						this->w /= scalar.w;
					}
					
					void divide(float xx, float yy, float zz, float ww){
						this->x /= xx;
						this->y /= yy;
						this->z /= zz;
						this->w /= ww;
					}
					
					void negate(){
						this->x = -this->x;
						this->y = -this->y;
						this->z = -this->z;
						this->w = -this->w;
					}
										
					void subtract(const Vector4f& vec){
						this->x -= vec.x;
						this->y -= vec.y;
						this->z -= vec.z;
						this->w -= vec.w;
					}
					
					void subtract(float subtractX, 
							float subtractY, float subtractZ, float subtractW){
						this->x -= subtractX;
						this->y -= subtractY;
						this->z -= subtractZ;
						this->w -= subtractW;
					}
					
					void normalize(){
						float length = this->x * this->x + this->y * this->y + this->z * this->z + this->w * this->w;
						if (length != 1.0f && length != 0.0f){
							length = 1.0f / sqrt(length);
							this->x *= length;
							this->y *= length;
							this->z *= length;
							this->w *= length;
						}
					}
					
					void max(const Vector4f& other){
						this->x = other.x > x ? other.x : this->x;
						this->y = other.y > y ? other.y : this->y;
						this->z = other.z > z ? other.z : this->z;
						this->w = other.w > w ? other.w : this->w;
					}
					
					void min(const Vector4f& other){
						this->x = other.x < x ? other.x : this->x;
						this->y = other.y < y ? other.y : this->y;
						this->z = other.z < z ? other.z : this->z;
						this->w = other.w < w ? other.w : this->w;
					}
					
					void zero(){
						this->x = this->y = this->z = this->w = 0;
					}
					
					float angleBetween(const Vector4f& otherVector) const{
						float dotProduct = dot(otherVector);
						float angle = acos(dotProduct);
						return angle;
					}
					
					void interpolate(const Vector4f& finalVec, float changeAmnt){
						this->x=(1-changeAmnt)*this->x + changeAmnt*finalVec.x;
						this->y=(1-changeAmnt)*this->y + changeAmnt*finalVec.y;
						this->z=(1-changeAmnt)*this->z + changeAmnt*finalVec.z;
						this->w=(1-changeAmnt)*this->w + changeAmnt*finalVec.w;
					}
					
					void interpolate(const Vector4f& beginVec,
									const Vector4f& finalVec, float changeAmnt){
						this->x=(1-changeAmnt)*beginVec.x + changeAmnt*finalVec.x;
						this->y=(1-changeAmnt)*beginVec.y + changeAmnt*finalVec.y;
						this->z=(1-changeAmnt)*beginVec.z + changeAmnt*finalVec.z;
						this->w=(1-changeAmnt)*beginVec.w + changeAmnt*finalVec.w;
					}
					
					static bool isValidVector(const Vector4f& vector){
				///   if (Float.isNaN(vector.x) ||
					//      Float.isNaN(vector.y) ||
				//        Float.isNaN(vector.z)||
				//        Float.isNaN(vector.w)) return false;
				//    if (Float.isInfinite(vector.x) ||
				//        Float.isInfinite(vector.y) ||
				//       Float.isInfinite(vector.z) ||
				//       Float.isInfinite(vector.w)) return false;
						return true;
					}
					
					bool isSimilar(const Vector4f& other, float epsilon) const{
						if (abs(other.x - this->x) > epsilon){
							return false;
						}
						if (abs(other.y - this->y) > epsilon){
							return false;
						}
						if (abs(other.z - this->z) > epsilon){
							return false;
						}
						if (abs(other.w - this->w) > epsilon){
							return false;
						}
						return true;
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
					
					void setY(float xy){
						this->y = xy;
					}
					
					float getZ() const{
						return this->z;
					}
					
					void setZ(float xz){
						this->z = xz;
					}
					
					float getW() const{
						return this->w;
					}
					
					void setW(float xw){
						this->w = xw;
					}

					float get(int index) const{
						switch (index) {
							case 0:
								return x;
							case 1:
								return y;
							case 2:
								return z;
							case 3:
								return w;
						}		
					}
					
					void set(int index, float value){
						switch (index) {
							case 0:
								x = value;
								return;
							case 1:
								y = value;
								return;
							case 2:
								z = value;
								return;
							case 3:
								w = value;
							return;
						}
					}
					
					Vector4f operator=(const Vector4f& a){
						this->x = a.x;
						this->y = a.y;
						this->z = a.z;
						this->w = a.w;
						return *this;
					}
					
					Vector4f operator=(const float& a){
						this->x = a;
						this->y = a;
						this->z = a;
						this->w = a;
						return *this;
					}
					
					Vector4f operator=(const int& a){
						this->x = (float)a;
						this->y = (float)a;
						this->z = (float)a;
						this->w = (float)a;
						return *this;
					}
					
					Vector4f operator=(const double& a){
						this->x = (float)a;
						this->y = (float)a;
						this->z = (float)a;
						this->w = (float)a;
						return *this;
					}
					
					Vector4f operator=(const float a[4]){
						this->x = a[0];
						this->y = a[1];
						this->z = a[2];
						this->w = a[3];
						return *this;
					}
					
					bool operator==(const Vector4f& a){
						if(this->x == a.x && this->y == a.y && this->z == a.z && this->w == a.w){
							return true;
						}
						return false;
					}
					
					bool operator!=(const Vector4f& a){
						if(this->x != a.x && this->y != a.y && this->z != a.z && this->w != a.w){
							return true;
						}
						return false;
					}
					
					Vector4f operator+(const Vector4f& a){
						return Vector4f(this->x+ a.x ,this->y + a.y ,this->z + a.z ,this->w + a.w);
					}
					
					Vector4f operator+(const float& a){
						return Vector4f(this->x+a ,this->y+a ,this->z + a ,this->w + a);
					}
					Vector4f operator+(const int& a){
						return Vector4f(this->x+(float)a ,this->y+(float)a ,this->z + (float)a ,this->w + (float)a);
					}
					
					Vector4f operator+(const double& a){
						return Vector4f(this->x+(float)a ,this->y+(float)a ,this->z + (float)a ,this->w + (float)a);
					}
					
					Vector4f operator-(const Vector4f& a){
						return Vector4f(this->x- a.x ,this->y - a.y ,this->z - a.z ,this->w - a.w);
					}
					
					Vector4f operator-(const float& a){
						return Vector4f(this->x-a ,this->y-a ,this->z - a ,this->w - a);
					}
					
					Vector4f operator-(const int& a){
						return Vector4f(this->x- (float)a ,this->y-(float)a ,this->z - (float)a ,this->w - (float)a);
					}
					
					Vector4f operator-(const double& a){
						return Vector4f(this->x- (float)a ,this->y-(float)a ,this->z - (float)a ,this->w - (float)a);
					}
					
					Vector4f operator*(const Vector4f& a){
						return Vector4f(this->x* a.x ,this->y * a.y ,this->z * a.z ,this->w * a.w);
					}
					
					Vector4f operator*(const float& a){
						return Vector4f(this->x* a ,this->y* a ,this->z * a ,this->w * a);
					}
					
					Vector4f operator*(const int& a){
						return Vector4f(this->x*(float)a ,this->y*(float)a ,this->z * (float)a ,this->w * (float)a);
					}
					
					Vector4f operator*(const double& a){
						return Vector4f(this->x*(float)a ,this->y*(float)a ,this->z * (float)a ,this->w * (float)a);
					}
					
					Vector4f operator/(const Vector4f& a){
						return Vector4f(this->x/ a.x ,this->y / a.y ,this->z / a.z ,this->w / a.w);
					}
					
					Vector4f operator/(const float& a){
						return Vector4f(this->x/ a ,this->y/ a ,this->z / a ,this->w / a);
					}
					
					Vector4f operator/(const int& a){
						return Vector4f(this->x/(float)a ,this->y/(float)a ,this->z / (float)a ,this->w / (float)a);
					}
					
					Vector4f operator/(const double& a){
						return Vector4f(this->x/(float)a ,this->y/(float)a ,this->z / (float)a ,this->w / (float)a);
					}
					
					Vector4f operator+=(const Vector4f& a){
						this->x += a.x;
						this->y += a.y;
						this->z += a.z;
						this->w += a.w;
						return *this;
					}
					
					Vector4f operator+=(const float& a){
						this->x += a;
						this->y += a;
						this->z += a;
						this->w += a;
						return *this;
					}
					
					Vector4f operator+=(const int& a){
						this->x += (float)a;
						this->y += (float)a;
						this->z += (float)a;
						this->w += (float)a;
						return *this;
					}
					
					Vector4f operator+=(const double& a){
						this->x += (float)a;
						this->y += (float)a;
						this->z += (float)a;
						this->w += (float)a;
						return *this;
					}
					
					Vector4f operator-=(const Vector4f& a){
						this->x -= a.x;
						this->y -= a.y;
						this->z -= a.z;
						this->w -= a.w;
						return *this;
					}
					
					Vector4f operator-=(const float& a){
						this->x -= a;
						this->y -= a;
						this->z -= a;
						this->w -= a;
						return *this;
					}
					
					Vector4f operator-=(const int& a){
						this->x -= (float)a;
						this->y -= (float)a;
						this->z -= (float)a;
						this->w -= (float)a;
						return *this;
					}
					
					Vector4f operator-=(const double& a){
						this->x -= (float)a;
						this->y -= (float)a;
						this->z -= (float)a;
						this->w -= (float)a;
						return *this;
					}
					
					Vector4f operator*=(const Vector4f& a){
						this->x *= a.x;
						this->y *= a.y;
						this->z *= a.z;
						this->w *= a.w;
						return *this;
					}
					
					Vector4f operator*=(const float& a){
						this->x *= a;
						this->y *= a;
						this->z *= a;
						this->w *= a;
						return *this;
					}
					
					Vector4f operator*=(const int& a){
						this->x *= (float)a;
						this->y *= (float)a;
						this->z *= (float)a;
						this->w *= (float)a;
						return *this;
					}
					
					Vector4f operator*=(const double& a){
						this->x *= (float)a;
						this->y *= (float)a;
						this->z *= (float)a;
						this->w *= (float)a;
						return *this;
					}
					
					Vector4f operator/=(const Vector4f& a){
						this->x /= a.x;
						this->y /= a.y;
						this->z /= a.z;
						this->w /= a.w;
						return *this;
					}
					
					Vector4f operator/=(const float& a){
						this->x /= a;
						this->y /= a;
						this->z /= a;
						this->w /= a;
						return *this;
					}
					
					Vector4f operator/=(const int& a){
						this->x /= (float)a;
						this->y /= (float)a;
						this->z /= (float)a;
						this->w /= (float)a;
						return *this;
					}
					
					Vector4f operator/=(const double& a){
						this->x /= (float)a;
						this->y /= (float)a;
						this->z /= (float)a;
						this->w /= (float)a;
						return *this;
					}
			};

			const Vector4f Vector4f::ZERO(0, 0, 0, 0);
			// const Vector4f Vector4f::NAN = new Vector4f(Float.NaN, Float.NaN, Float.NaN, Float.NaN);
			const Vector4f Vector4f::UNIT_X(1, 0, 0, 0);
			const Vector4f Vector4f::UNIT_Y(0, 1, 0, 0);
			const Vector4f Vector4f::UNIT_Z(0, 0, 1, 0);
			const Vector4f Vector4f::UNIT_W(0, 0, 0, 1);
			const Vector4f Vector4f::UNIT_XYZW(1, 1, 1, 1);

		}

	}

}