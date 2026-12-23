#include "PhysicsWorld.h"
#include <cmath>
// ------------------------------ HARRY TIDEY ----------------------------------
// Welcome to the file that made me originally realise i chose a rediculous amount of work for what was meant to be a simple subsystem module. hope you enjoy
// ----------------------------- MY LAST STAND ---------------------------------

int PhysicsWorld::addParticle(Vec2 pos, float mass, float radius) {
    // Construct the PointMass directly in-place at the back of the vector
    particles.emplace_back(pos, mass, radius);

    // Return an integer index rather than a pointer/reference:
    // std::vector reallocates its memory when growing, which would invalidate raw pointers.
    // had no idea about this and took forever to figure out why my particles were disappearing so this is a good reminder to always use indices instead of pointers when working with std::vector
    return static_cast<int>(particles.size()) - 1;
}

void PhysicsWorld::clear() {
    // Wipe all particles so test scenes can be cleanly reset fr debigging
    
    constraints.clear();
    particles.clear();
}

int PhysicsWorld::addDistanceConstraint(int a, int b, float compliance, float restLength) {
    if (a < 0 || b < 0 || a == b ||// kept crashing on second frame so ive added bounds check so bad indices fail safely instead of crashing
        a >= static_cast<int>(particles.size()) ||
        b >= static_cast<int>(particles.size())) {
        return -1;
    }

    if (restLength < 0.0f) {
        restLength = (particles[b].position - particles[a].position).length();
    }

    constraints.emplace_back(a, b, restLength, compliance);
    return static_cast<int>(constraints.size()) - 1;
}

const std::vector<DistanceConstraint>& PhysicsWorld::getConstraints() const {
    return constraints;
}

void PhysicsWorld::setBounds(float width, float height) {
    // Sync simulation boundaries with the SDL window dimensions on startup
    worldWidth = width;
    worldHeight = height;
}

const std::vector<PointMass>& PhysicsWorld::getParticles() const {
    // Return a const reference so the renderer can read positions without copying the vector every frame
    return particles;
}

void PhysicsWorld::setSubSteps(int steps) {
    subSteps = steps < 1 ? 1 : steps;
}

int PhysicsWorld::getSubSteps() const {
    return subSteps;
}

void PhysicsWorld::step(float dt) {
    // Guard against zero or negative time steps
    if (dt <= 0.0f) return;
    float dtSub = dt / static_cast<float>(subSteps); // calculate the time slice

    for (int s = 0; s < subSteps; ++s) {
        for (PointMass& p : particles) {
            if (p.isPinned()) continue;

            p.prevPosition = p.position; // Snapshot current position so next frame can calc displacement
            p.velocity += (gravity + p.acceleration) * dtSub; // Update velocity based on acceleration and gravity
            p.position += p.velocity * dtSub; // Update position based on velocity

        }
        //CONSTRAINTS GO HERE
		//they are now here calm down past me, they are now here
        for (DistanceConstraint& c : constraints) {
			if (c.broken) continue; // Skip broken constraints, fyi: i love my discovery of the "if () continue;" line so helpfull
			c.lambda = 0.0f; // Reset Lagrange multiplier per substep (Müller et al., 2020), took some serious reading to understand this paper btw. who knew this stuff was so complicated

            PointMass& pA = particles[c.a];
			PointMass& pB = particles[c.b];

            float w1 = pA.invMass;
			float w2 = pB.invMass;
			float wSum = w1 + w2;
            if (wSum <= 0.0f) continue;

            Vec2 delta = pB.position - pA.position;
            float dist = delta.length();
            if (dist <= 1e-6f) continue; // dont devide by zero basicaly

            Vec2 n = delta / dist;
            float C = dist - c.restLength;
            float alphaTilde = c.compliance / (dtSub * dtSub);

            float deltaLambda = (-C - alphaTilde * c.lambda) / (wSum + alphaTilde);
            c.lambda += deltaLambda;

            Vec2 correction = n * deltaLambda;
            pA.position -= w1 * correction;
            pB.position += w2 * correction; // replaced from w1 because im stupid and broke it with 1 wrong number and it took me FOREVER TO FIND (currently 2:46am)
        }


        for (PointMass& p : particles) {
            if (p.isPinned()) continue;

            Vec2 preClampVel = (p.position - p.prevPosition) / dtSub; // Calculate velocity before clamping
            bool hitFloor = false;
            bool hitCeiling = false;
            bool hitRight = false;
            bool hitLeft = false;

            if (p.position.y > worldHeight - p.radius) {
                p.position.y = worldHeight - p.radius;
                hitFloor = true;
            }
            // Ceiling 95
            else if (p.position.y < p.radius) {
                p.position.y = p.radius;
                hitCeiling = true;
            }

            // Right wall
            if (p.position.x > worldWidth - p.radius) {
                p.position.x = worldWidth - p.radius;
                hitRight = true;
            }
            // Left wall
            else if (p.position.x < p.radius) {
                p.position.x = p.radius;
                hitLeft = true;
            }


            p.velocity = (p.position - p.prevPosition) / dtSub; // Update velocity after clamping

            if (hitFloor && preClampVel.y > 0.0f) {
                p.velocity.y = (std::abs(preClampVel.y) < 2.0f * gravity.y * dtSub) ? 0.0f : -preClampVel.y * bounce; //std::abs(preClampVel.y) < 2.0f * gravity.y * dtSub ? p.velocity.y = 0.0f : p.velocity.y = -preClampVel.y * bounce; // i officially hate this line of code but it works
            }

            if (hitCeiling && preClampVel.y < 0.0f) {
                p.velocity.y = -preClampVel.y * bounce;
            }

            if (hitRight && preClampVel.x > 0.0f) {
                p.velocity.x = -preClampVel.x * bounce;
            }

            if (hitLeft && preClampVel.x < 0.0f) {
                p.velocity.x = -preClampVel.x * bounce;
            }

            if (damping > 0.0f) {
                p.velocity = p.velocity * std::exp(-damping * dtSub); // Apply damping to velocity
            }
            // i would like to sinceirly apologize for the maths used and agregous ammount of time it took to figure out how to make this work, but it works and that is all that matters

        }
    }

    for (PointMass& p: particles) {
		p.acceleration = Vec2(0.0f, 0.0f); // Clear per frame acceleration so forces don't build up
    }

	// yes im keeping this here commented out because i refuse to delete the original verlet integration code
	// it was a lot of work and i want to keep it for posterity and the report
    
    
    //// Iterate by reference (&) so we mutate the actual PointMass instances inside the vector
    //for (PointMass& p : particles) {
    //    // Static/anchor particles do not integrate or move
    //    if (p.isPinned()) continue;
    //
    //    // Report Notes for future forgetful confused harry
    //    // Verlet Integration
    //    // 1. Implicit velocity: Verlet stores no explicit velocity vector instead
    //    //    velocity is derived from how far the particle moved since the previous tick
    //    Vec2 displacement = p.position - p.oldPosition;
    //
    //    // 2. Snapshot current position BEFORE advancing it so next frame can compute displacement
    //    p.oldPosition = p.position;
    //
    //    // 3. Advance position: x_new = x + (x - x_old) + a * dt^2
    //    p.position += displacement + (gravity + p.acceleration) * (dt * dt);
    //
    //    // 4. Clear per-frame acceleration so forces don't build up
    //    p.acceleration = Vec2(0.0f, 0.0f);
    //
    //    // Window-Edge Clamping with Bounce
    //    // good note for problems I had: Simply clamping p.position leaves p.oldPosition on the wrong side, which keeps
    //    // (position - oldPosition) pointing into the wall
    //    // To bounce record the incoming step (vy / vx) snap position to the boundary and place oldPosition
    //    // ahead of the new position scaled by bounce so next frames displacement points inward. boom we have a bounce, in theory at the moment.
    //
    //    // Floor 
    //    if (p.position.y > worldHeight - p.radius) {
    //        float vy = p.position.y - p.oldPosition.y;
    //        p.position.y = worldHeight - p.radius;
    //        if (std::abs(vy) < 2.0f * gravity.y * dt *dt) {
    //            p.oldPosition.y = p.position.y; // if the particle is moving slowly enough just stop it
    //        }
    //        else {
    //            p.oldPosition.y = p.position.y + vy * bounce;
    //        }
    //    }
    //    // Ceiling 
    //    else if (p.position.y < p.radius) {
    //        float vy = p.position.y - p.oldPosition.y;
    //        p.position.y = p.radius;
    //        p.oldPosition.y = p.position.y + vy * bounce;
    //    }
    //
    //    // Right wall
    //    if (p.position.x > worldWidth - p.radius) {
    //        float vx = p.position.x - p.oldPosition.x;
    //        p.position.x = worldWidth - p.radius;
    //        p.oldPosition.x = p.position.x + vx * bounce;
    //    }
    //    // Left wall
    //    else if (p.position.x < p.radius) {
    //        float vx = p.position.x - p.oldPosition.x;
    //        p.position.x = p.radius;
    //        p.oldPosition.x = p.position.x + vx * bounce;
    //    }
    //}
}

