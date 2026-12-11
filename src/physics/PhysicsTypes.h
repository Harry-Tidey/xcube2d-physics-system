#pragma once
#include "Vec2.h"

struct PointMass {
	Vec2 position;
	Vec2 oldPosition;
	Vec2 acceleration;

	bool isPinned = false; // If true, the point mass will not move, regardless of forces applied to it

	float invMass = 1.0f; // Inverse mass, where 0 means infinite mass (unmovable object)
	float radius = 5.0f; // a sensible visible default for visability

	PointMass() = default;

	PointMass(Vec2 pos, float mass = 1.0f, float r = 5.0f)
		: position(pos), oldPosition(pos), invMass(mass > 0.0f ? 1.0f / mass : 0.0f), radius(r) {}
};