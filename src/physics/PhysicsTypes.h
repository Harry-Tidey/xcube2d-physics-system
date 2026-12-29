#pragma once
#include <cstdint>
#include "Vec2.h"


struct PointMass {
	Vec2 position;
	Vec2 prevPosition; // previosly oldPosition, renamed for restructure
	Vec2 velocity; // not used in Verlet integration, but in Symplectic Euler restructure
	Vec2 acceleration;

	float invMass = 1.0f; // Inverse mass, where 0 means infinite mass (unmovable object)
	float radius = 5.0f; // a sensible visible default for visability

	uint32_t collisionLayer = 1u; // Bit identifying which layer this particle sits on
	uint32_t collisionMask = 0xFFFFFFFFu; // Bitmask of collider layers it hits (default: all)


	bool isPinned() const {// If true, the point mass will not move, regardless of forces applied to it
		return invMass == 0.0f;
	}

	PointMass() = default;

	PointMass(Vec2 pos, float mass = 1.0f, float r = 5.0f)
		: position(pos), prevPosition(pos), invMass(mass > 0.0f ? 1.0f / mass : 0.0f), radius(r) {}
};

struct DistanceConstraint {
// variable shadowing
// Member Variables
	int a = -1;
	int b = -1;
	float restLength = 0.0f; // taget distance in px
	float compliance = 0.0f; // 0 = rigidbody, higher = more stretchy
	float lambda = 0.0f; // Accumulated multiplier, reset each substep

	float breakForce = 0.0f; // Tention before breaking
	float lastForce = 0.0f; // peak force in last substep (for debug coloring)
	bool tensionOnly = false; // true = no resistance to compression (like rope), false = like a rod 
	bool broken = false; 

	DistanceConstraint() = default;

// Constructor Parameters
	DistanceConstraint(int idxA, int idxB, float rest, float comp = 0.0f, float maxForce = 0.0f, bool isTensionOnly = false)
		: a(idxA), b(idxB), restLength(rest), compliance(comp), breakForce(maxForce), tensionOnly(isTensionOnly) {}
};

// immovable obstacle
struct CircleCollider {
//member variables
	Vec2 center;
	float radius = 20.0f;
	uint32_t collisionLayer = 1u; // Matched against each particle's collisionMask

	CircleCollider() = default;
//Constructor Parameters
	CircleCollider(Vec2 c, float r, uint32_t layer = 1u)
		: center(c), radius(r), collisionLayer(layer) {
	}
};

// immovable line
// thickness is radius acting like thinkness
struct SegmentCollider {
//member variables
	Vec2 a;
	Vec2 b;
	float thickness = 8.0f;
	uint32_t collisionLayer = 1u; // Matched against each particle's collisionMask

	SegmentCollider() = default;
//Constructor Parameters
	SegmentCollider(Vec2 start, Vec2 end, float thick = 8.0f, uint32_t layer = 1u)
		: a(start), b(end), thickness(thick), collisionLayer(layer) {
	}
};