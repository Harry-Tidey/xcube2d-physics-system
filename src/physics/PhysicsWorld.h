#pragma once
#include <vector>
#include "PhysicsTypes.h"

class PhysicsWorld { //
    std::vector<PointMass> particles; //hold particals in memory
    std::vector<DistanceConstraint> constraints; //
    Vec2 gravity = Vec2(0.0f, 980.0f); // Gravity in pixels per second squared (100px = 1 meter)
    float worldWidth = 800.0f; // Width of the world in pixels
    float worldHeight = 600.0f; // Height of the world in pixels
    float bounce = 0.5f; // how much speed a partical keeps after hit
	int subSteps = 8; // number of substeps for the physics simulation (part of restructure)
	float damping = 0.1f; // air resistance

public:
    int addParticle(Vec2 pos, float mass = 1.0f, float radius = 5.0f);
    void step(float dt); // XPBD sub-stepped tick, old Verlet tick, edge clamp
    void clear(); // calls particles.clear for debugging
    void setBounds(float width, float height); // update worldWidth and worldHeight
    const std::vector<PointMass>& getParticles() const;
    void setSubSteps(int steps);
    int getSubSteps() const;
    int addDistanceConstraint(int a, int b, float compliance = 0.0f, float restLength = -1.0f);
    const std::vector<DistanceConstraint>& getConstraints() const;
};