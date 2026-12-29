// the longer i work on this project the worse my typing seems to get and takes longer to do simeple things, coding is fun i promise :0
#pragma once
#include <vector>
#include <functional> // std::fucntion break callback
#include "PhysicsTypes.h"

class PhysicsWorld { //
    std::vector<PointMass> particles; //hold particals in memory
    std::vector<DistanceConstraint> constraints;
    std::vector<CircleCollider> circles;
    std::vector<SegmentCollider> segments;

    Vec2 gravity = Vec2(0.0f, 980.0f); // Gravity in pixels per second squared (100px = 1 meter)
    float worldWidth = 800.0f; // Width of the world in pixels
    float worldHeight = 600.0f; // Height of the world in pixels
    float bounce = 0.5f; // how much speed a partical keeps after hit
	int subSteps = 8; // number of substeps for the physics simulation (part of restructure)
	float damping = 0.1f; // air resistance
    float groundFriction = 2.0f; // I wonder what this does
    //adding interaction
    int draggedIdx = -1;            // -1 means nothing is currently grabbed
    Vec2 dragTarget;                // Current mouse position in world coordinates
    float dragCompliance = 0.001f;  // Softness of the grab tether (lets bridge ramp yellow, red before snapping)
    float dragDamping = 15.0f;      // Stops grabbed nodes ringing back and forth under the cursor
    float dragMaxSpeed = 1500.0f;   // Safety cap px/s so mouse flicks cannot blow up cloth nodes

    std::function<void(int, float)> onConstraintBroken; // so things can react to broken constrains, game loss / points loss in any project

    void resolveCirclePush(Vec2& pos, float particleRadius, const Vec2& obsCenter, float obsRadius, Vec2& normalSum, int& hitCount) const; // shared by CircleColliser and SegmentCollider

public:

    int addParticle(Vec2 pos, float mass = 1.0f, float radius = 5.0f);
    int addDistanceConstraint(int a, int b, float compliance = 0.0f, float restLength = -1.0f, float breakForce = 0.0f, bool tensionOnly = false);

    // static obsticals
    int addCircleCollider(Vec2 center, float radius, uint32_t collisionLayer = 1u);            // line 39 — KEEP
    int addSegmentCollider(Vec2 a, Vec2 b, float thickness = 8.0f, uint32_t collisionLayer = 1u); // line 40 — KEEP

    // shape builders
    int createRope(Vec2 start, Vec2 end, int segments, float compliance = 0.0f, float breakForce = 0.0f, bool pinStart = true, bool pinEnd = false, float nodeMass = 1.0f);
    int createCloth(Vec2 topLeft, int cols, int rows, float spacing, float compliance = 0.0005f, float breakForce = 0.0f);
    int createSoftBox(Vec2 center, float width, float Height, int cols, int rows, float compliance = 0.0008f);

    // simControls
    void step(float dt); // XPBD sub-stepped tick, old Verlet tick, edge clamp
    void clear(); // calls particles.clear for debugging
    void setBounds(float width, float height); // update worldWidth and worldHeight
    void setSubSteps(int steps);
    void setGroundFriction(float friction);
    void setOnConstraintBroken(std::function<void(int, float)> callback);
    
    bool setParticleCollisionFilter(int particleIdx, uint32_t layer, uint32_t mask);// Updates a particle's layer and mask bits after creation (returns false if out of range)
    bool setConstraintBreakForce(int constraintIdx, float breakForce);    // Sets a link's break threshold after creation (0 = unbreakable; returns false if out of range)


    // interactions
    int findNearestParticle(Vec2 pos, float maxRadius = 24.0f, bool dynamicOnly = true) const;
    void startDrag(int particleIndex, Vec2 target);
    void updateDrag(Vec2 target);
    void endDrag();
    int getDraggedIndex() const;
    Vec2 getDragTarget() const;
    int cutConstraintsAlongSegment(Vec2 start, Vec2 end, float hitRadius = 6.0f);

    // read only for MyEngineSystem
    const std::vector<DistanceConstraint>& getConstraints() const;
    const std::vector<PointMass>& getParticles() const;
    const std::vector<CircleCollider>& getCircles() const;
    const std::vector<SegmentCollider>& getSegments() const;
    int getSubSteps() const;

};