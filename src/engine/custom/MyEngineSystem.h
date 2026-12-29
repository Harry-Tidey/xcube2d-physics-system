#ifndef __MY_ENGINE_H__
#define __MY_ENGINE_H__

#pragma once

#include "../EngineCommon.h"
#include "../GraphicsEngine.h"
#include "../../physics/PhysicsWorld.h"

class MyEngineSystem {
	friend class XCube2Engine;
	private:	
	PhysicsWorld world; // Physics simulation world

	

	public:
	
	void initBounds(float width, float height); // Initialize the physics world bounds
	int addParticle(Vec2 pos, float mass = 1.0f, float radius = 5.0f); // Add a particle to the physics world
	int addDistanceConstraint(int a, int b, float compliance = 0.0f, float restLength = -1.0f, float breakForce = 0.0f, bool tensionOnly = false);

	// New collider & shape builder wrappers
	int addCircleCollider(Vec2 center, float radius, uint32_t collisionLayer = 1u);
	int addSegmentCollider(Vec2 a, Vec2 b, float thickness = 8.0f, uint32_t collisionLayer = 1u);	
	int createRope(Vec2 start, Vec2 end, int segments, float compliance = 0.0f,
		float breakForce = 0.0f, bool pinStart = true, bool pinEnd = false,
		float nodeMass = 1.0f);
	int createCloth(Vec2 topLeft, int cols, int rows, float spacing,
		float compliance = 0.0005f, float breakForce = 0.0f);
	int createSoftBox(Vec2 center, float width, float height, int cols, int rows,
		float compliance = 0.0008f);

	void setSubSteps(int steps);
	void setGroundFriction(float friction);
	bool setParticleCollisionFilter(int particleIdx, uint32_t layer, uint32_t mask);
	bool setConstraintBreakForce(int constraintIdx, float breakForce);

	// Read-only accessors so MyGame can render sprites and HUD telemetry without breaking decoupling
	const std::vector<PointMass>& getParticles() const;
	const std::vector<DistanceConstraint>& getConstraints() const;
	const std::vector<CircleCollider>& getCircles() const;
	const std::vector<SegmentCollider>& getSegments() const;
	int getSubSteps() const;

	void setOnConstraintBroken(std::function<void(int, float)> callback);
	void clearWorld();
	void step(float dt); // Advance the physics simulation by a time step
	void debugRender(std::shared_ptr<GraphicsEngine> gfx); // Render debug information as coloured squares
	
	// Interactive mouse grabbing & cutting wrappers
	int findNearestParticle(Vec2 pos, float maxRadius = 24.0f, bool dynamicOnly = true) const;
	void startDrag(int particleIndex, Vec2 target);
	void updateDrag(Vec2 target);
	void endDrag();
	int cutConstraintsAlongSegment(Vec2 start, Vec2 end, float hitRadius = 6.0f);

	MyEngineSystem();
	~MyEngineSystem();
};

#endif