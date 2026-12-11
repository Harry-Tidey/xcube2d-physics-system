#pragma once
#include <cmath>

struct Vec2 {	//struct instead of a class so x and y are public by default
	float x = 0.0f;
	float y = 0.0f;
	Vec2() = default;// use the 0.0f default values for x and y to stop garbage values from being used
	Vec2(float x, float y) : x(x), y(y) {}// constructor to initialize x and y with given values
	//------------------------------------------------------------------------------
	Vec2 operator+(const Vec2& other) const {// addition operator
		return Vec2(x + other.x, y + other.y);
	}
	Vec2 operator-(const Vec2& other) const {// subtraction operator
		return Vec2(x - other.x, y - other.y);
	}
	//------------------------------------------------------------------------------
	Vec2 operator*(float s) const {// scalar multiplication operator
		return Vec2(x * s, y * s);
	}
	Vec2 operator/(float s) const {// scalar division operator
		return Vec2(x / s, y / s);
	}
	//------------------------------------------------------------------------------
	Vec2& operator+=(const Vec2& other) {// addition assignment operator
		x += other.x;
		y += other.y;
		return *this;
	}
	Vec2& operator-=(const Vec2& other) {// subtraction assignment operator
		x -= other.x;
		y -= other.y;
		return *this;
	}
	//------------------------------------------------------------------------------
	

	float dot(const Vec2& other) const {
		return x * other.x + y * other.y;
	}
	float lengthSquared() const {// separate from length() to avoid unnecessary sqrt calls
		return x * x + y * y;
	}
	float length() const {
		return std::sqrt(lengthSquared());
	}

	Vec2 normalised() const {
		float lenSq = lengthSquared();
		if (lenSq <= 1e-8f) {
			return Vec2(0.0f, 0.0f); // Return a zero vector if the length is too small to stop dividing by zero
		}
		else {
			float len = std::sqrt(lenSq);
			return Vec2(x / len, y / len);
		}
	
	}
};

inline Vec2 operator*(float s, const Vec2& v) {// Scalar multiplication operator with scalar on the left, allowing for expressions like 2.0f * v
	return Vec2(v.x * s, v.y * s);             // because the member operator* only allows v * 2.0f it got annoying enough for me to add this
}
