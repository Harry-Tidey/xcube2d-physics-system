#pragma once
#include <cmath>

struct Vec2 {	//struct instead of a class so x and y are public by default
	float x = 0.0f;
	float y = 0.0f;
	Vec2() = default;// use the 0.0f default values for x and y to stop garbage values from being used
	Vec2(float x, float y) : x(x), y(y) {}// constructor to initialize x and y with given values

	Vec2 operator+(const Vec2& other) const {// addition operator
		return Vec2(x + other.x, y + other.y);
	}
	Vec2 operator*(float s) const {// scalar multiplication operator
		return Vec2(x * s, y * s);
	}
	Vec2 operator+=(const Vec2& other) {// addition assignment operator
		x += other.x;
		y += other.y;
		return *this;
	}

	
};

