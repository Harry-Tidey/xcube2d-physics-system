#pragma once
#include "Vec2.h"

struct PointMass {
	Vec2 position;
	Vec2 prevPosition; // previosly oldPosition, renamed for restructure
	Vec2 velocity; // not used in Verlet integration, but in Symplectic Euler restructure
	Vec2 acceleration;

	float invMass = 1.0f; // Inverse mass, where 0 means infinite mass (unmovable object)
	float radius = 5.0f; // a sensible visible default for visability

	//bool isPinned = false; old code kept for reporting sake, 
	bool isPinned() const {// If true, the point mass will not move, regardless of forces applied to it
		return invMass == 0.0f;
	}

	PointMass() = default;

	PointMass(Vec2 pos, float mass = 1.0f, float r = 5.0f)
		: position(pos), prevPosition(pos), invMass(mass > 0.0f ? 1.0f / mass : 0.0f), radius(r) {}
};

struct DistanceConstraint {
	int a = -1;
	int b = -1;
	float restLength = 0.0f;
	float compliance = 0.0f; // 0 = rigidbody, higher = more stretchy (for future self: VERY SENSITIVE, 0.01-0.05 is fine!)
	float lambda = 0.0f; // Accumulated multiplier, reset each substep
	bool broken = false; // self explanatory really

	DistanceConstraint() = default;

	DistanceConstraint(int idxA, int idxB, float rest, float comp = 0.0f)
		: a(idxA), b(idxB), restLength(rest), compliance(comp) {
	};
};