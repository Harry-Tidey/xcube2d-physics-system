#include "PhysicsWorld.h"
#include <cmath>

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
    particles.clear();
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

void PhysicsWorld::step(float dt) {
    // Guard against zero or negative time steps
    if (dt <= 0.0f) return;

    // Iterate by reference (&) so we mutate the actual PointMass instances inside the vector
    for (PointMass& p : particles) {
        // Static/anchor particles do not integrate or move
        if (p.isPinned()) continue;

        // Report Notes for future forgetful confused harry
        // Verlet Integration
        // 1. Implicit velocity: Verlet stores no explicit velocity vector instead
        //    velocity is derived from how far the particle moved since the previous tick
        Vec2 displacement = p.position - p.oldPosition;

        // 2. Snapshot current position BEFORE advancing it so next frame can compute displacement
        p.oldPosition = p.position;

        // 3. Advance position: x_new = x + (x - x_old) + a * dt^2
        p.position += displacement + (gravity + p.acceleration) * (dt * dt);

        // 4. Clear per-frame acceleration so forces don't build up
        p.acceleration = Vec2(0.0f, 0.0f);

        // Window-Edge Clamping with Bounce
        // good note for problems I had: Simply clamping p.position leaves p.oldPosition on the wrong side, which keeps
        // (position - oldPosition) pointing into the wall
        // To bounce record the incoming step (vy / vx) snap position to the boundary and place oldPosition
        // ahead of the new position scaled by bounce so next frames displacement points inward. boom we have a bounce, in theory at the moment.

        // Floor 
        if (p.position.y > worldHeight - p.radius) {
            float vy = p.position.y - p.oldPosition.y;
            p.position.y = worldHeight - p.radius;
            if (std::abs(vy) < 2.0f * gravity.y * dt *dt) {
                p.oldPosition.y = p.position.y; // if the particle is moving slowly enough just stop it
            }
            else {
                p.oldPosition.y = p.position.y + vy * bounce;
            }
        }
        // Ceiling 
        else if (p.position.y < p.radius) {
            float vy = p.position.y - p.oldPosition.y;
            p.position.y = p.radius;
            p.oldPosition.y = p.position.y + vy * bounce;
        }

        // Right wall
        if (p.position.x > worldWidth - p.radius) {
            float vx = p.position.x - p.oldPosition.x;
            p.position.x = worldWidth - p.radius;
            p.oldPosition.x = p.position.x + vx * bounce;
        }
        // Left wall
        else if (p.position.x < p.radius) {
            float vx = p.position.x - p.oldPosition.x;
            p.position.x = p.radius;
            p.oldPosition.x = p.position.x + vx * bounce;
        }
    }
}

