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
	int addDistanceConstraint(int a, int b, float compliance = 0.0f, float restLength = -1.0f);
	void step(float dt); // Advance the physics simulation by a time step
	void debugRender(std::shared_ptr<GraphicsEngine> gfx); // Render debug information as coloured squares
	


	MyEngineSystem();
	~MyEngineSystem();
};

#endif