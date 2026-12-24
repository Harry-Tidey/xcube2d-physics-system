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
    return static_cast<int>(particles.size()) - 1;
}

int PhysicsWorld::addDistanceConstraint(int a, int b, float compliance, float restLength, float breakForce, bool tensionOnly) {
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

int PhysicsWorld::addCircleCollider(Vec2 center, float radius) {
	circles.emplace_back(center, radius);
	return static_cast<int>(circles.size()) - 1;
}

int PhysicsWorld::addSegmentCollider(Vec2 a, Vec2 b, float thickness) {
	segments.emplace_back(a, b, thickness);
	return static_cast<int>(segments.size()) - 1;
}

void PhysicsWorld::clear() {
    // Wipe all particles so test scenes can be cleanly reset fr debigging

    constraints.clear();
    particles.clear();
    circles.clear();
    segments.clear();
}

void PhysicsWorld::setOnConstraintBroken(std::function<void(int, float)> callback) {onConstraintBroken = std::move(callback);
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

// Read-only access to static circles for MyEngineSystem::debugRender
const std::vector<CircleCollider>& PhysicsWorld::getCircles() const { return circles; }

// static ramps/segments for MyEngineSystem::debugRender
const std::vector<SegmentCollider>& PhysicsWorld::getSegments() const { return segments; }

void PhysicsWorld::setSubSteps(int steps) {
    subSteps = steps < 1 ? 1 : steps; // Clamp to >= 1 so dt / subSteps can never divide by zero
}

int PhysicsWorld::getSubSteps() const {
    return subSteps;
}

//shape builders

int PhysicsWorld::createRope(Vec2 start, Vec2 end, int numSegments, float compliance,
    float breakForce, bool pinStart, bool pinEnd, float nodeMass) {
    if (numSegments < 1) return -1;

    int firstIdx = static_cast<int>(particles.size());
    int prevIdx = -1;

    // Spawn (numSegments + 1) evenly spaced nodes from start to end
    for (int i = 0; i <= numSegments; ++i) {
        float t = static_cast<float>(i) / static_cast<float>(numSegments);
        Vec2 pos = start + (end - start) * t;

        bool isPinnedNode = (i == 0 && pinStart) || (i == numSegments && pinEnd);
        float mass = isPinnedNode ? 0.0f : nodeMass;

        int currIdx = addParticle(pos, mass, 5.0f);
        if (prevIdx != -1) {
            // tensionOnly = true so the rope goes blleehheeh
            addDistanceConstraint(prevIdx, currIdx, compliance, -1.0f, breakForce, true);
        }
        prevIdx = currIdx;
    }

    return firstIdx;
}

int PhysicsWorld::createCloth(Vec2 topLeft, int cols, int rows, float spacing,
    float compliance, float breakForce) {
    if (cols < 2 || rows < 2) return -1;

    int firstIdx = static_cast<int>(particles.size());
    // Temporary lookup grid maps (row, col) to global indices inside PhysicsWorld::particles
    std::vector<int> grid(rows * cols, -1);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            Vec2 pos = topLeft + Vec2(c * spacing, r * spacing);
            // Pin top row corners and every 3rd node so the cloth hangs in natural drapes
            bool pin = (r == 0) && (c == 0 || c == cols - 1 || c % 3 == 0);
            grid[r * cols + c] = addParticle(pos, pin ? 0.0f : 0.6f, 4.0f);
        }
    }

    // Bend skip-links need to be softer than structural links so fabric folds smoothly
    // (If compliance == 0.0f, give skip-links 0.05f instead of making them stiff cardboard)
    float bendCompliance = (compliance > 0.0f) ? (compliance * 8.0f) : 0.05f;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int curr = grid[r * cols + c];

            // Structural links: connect right and downward neighbours (tensionOnly = true)
            if (c + 1 < cols) {
                addDistanceConstraint(curr, grid[r * cols + (c + 1)], compliance, -1.0f, breakForce, true);
            }
            if (r + 1 < rows) {
                addDistanceConstraint(curr, grid[(r + 1) * cols + c], compliance, -1.0f, breakForce, true);
            }

            // 2-hop bending skip-links: jump over one neighbour to resist sharp 180-degree creases
            // without needing expensive 3-point angle/atan2 math
            if (c + 2 < cols) {
                addDistanceConstraint(curr, grid[r * cols + (c + 2)], bendCompliance, -1.0f, breakForce, true);
            }
            if (r + 2 < rows) {
                addDistanceConstraint(curr, grid[(r + 2) * cols + c], bendCompliance, -1.0f, breakForce, true);
            }
        }
    }

    return firstIdx;
}

int PhysicsWorld::createSoftBox(Vec2 center, float width, float height, int cols, int rows,
    float compliance) {
    if (cols < 2 || rows < 2) return -1;

    int firstIdx = static_cast<int>(particles.size());
    Vec2 topLeft = center - Vec2(width * 0.5f, height * 0.5f);
    float dx = width / static_cast<float>(cols - 1);
    float dy = height / static_cast<float>(rows - 1);

    std::vector<int> grid(rows * cols, -1);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            Vec2 pos = topLeft + Vec2(c * dx, r * dy);
            grid[r * cols + c] = addParticle(pos, 1.0f, 5.0f);
        }
    }

    // tensionOnly = false on every link so the box resists BOTH stretching and squashing
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int curr = grid[r * cols + c];

            if (c + 1 < cols) { // Horizontal and vertical outer/inner grid struts

                addDistanceConstraint(curr, grid[r * cols + (c + 1)], compliance, -1.0f, 0.0f, false);
            }
            if (r + 1 < rows) {
                addDistanceConstraint(curr, grid[(r + 1) * cols + c], compliance, -1.0f, 0.0f, false);
            }

            // Diagonal cross-bracing prevents the square from shearing flat like a parallelogram
            if (c + 1 < cols && r + 1 < rows) {
                int right = grid[r * cols + (c + 1)];
                int below = grid[(r + 1) * cols + c];
                int diag = grid[(r + 1) * cols + (c + 1)];
                addDistanceConstraint(curr, diag, compliance, -1.0f, 0.0f, false);
                addDistanceConstraint(right, below, compliance, -1.0f, 0.0f, false);
            }
        }
    }

    return firstIdx;
}

// collision helper

void PhysicsWorld::resolveCirclePush(Vec2& pos, float particleRadius, const Vec2& obsCenter,
    float obsRadius, Vec2& normalSum, int& hitCount) const {
    Vec2 diff = pos - obsCenter;
    float minDist = particleRadius + obsRadius;
    float distSq = diff.lengthSquared();

    // Only push out when actually overlapping (compare squared distances to skip sqrt on misses)
    if (distSq < minDist * minDist) {
        float dist = std::sqrt(distSq);
        // If particle sits exactly at obsCenter, default upward so we never divide by zero
        Vec2 n = (dist > 1e-6f) ? (diff / dist) : Vec2(0.0f, -1.0f);
        pos += n * (minDist - dist);
        // Sum normals so simultaneous corner hits average into a clean bisector normal
        normalSum += n;
        ++hitCount;
    }
}

//substepped XPBD Loop

void PhysicsWorld::step(float dt) {
    // Guard against zero or negative time steps
    if (dt <= 0.0f) return;

    // Reset peak force once per frame so mid-frame spikes actually show up in the stress renderer
    for (DistanceConstraint& c : constraints) {
        c.lastForce = 0.0f;
    }

    float dtSub = dt / static_cast<float>(subSteps); // calculate the time slice
    float sleepSpeed = 2.0f * gravity.length() * dtSub; // stops resting particles from micro-bouncing forever

    for (int s = 0; s < subSteps; ++s) {
        for (PointMass& p : particles) {
            if (p.isPinned()) continue;
            p.prevPosition = p.position; // Snapshot current position so next frame can calc displacement
            p.velocity += (gravity + p.acceleration) * dtSub; // Update velocity based on acceleration and gravity
            p.position += p.velocity * dtSub; // Update position based on velocity
        }

        //CONSTRAINTS GO HERE
        //they are now here calm down past me, they are now here
        for (size_t i = 0; i < constraints.size(); ++i) { // indexed loop now so we can pass i to onConstraintBroken
            DistanceConstraint& c = constraints[i];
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

            float C = dist - c.restLength;
            if (c.tensionOnly && C <= 0.0f) continue; // let ropes/cloth go limp when squished instead of pushing back

            Vec2 n = delta / dist;
            float alphaTilde = c.compliance / (dtSub * dtSub);

            float deltaLambda = (-C - alphaTilde * c.lambda) / (wSum + alphaTilde);
            c.lambda += deltaLambda;

            float force = std::abs(c.lambda) / (dtSub * dtSub); // actual physical force (F = k*x)
            if (force > c.lastForce) c.lastForce = force;

            // Snap before moving anything so a breaking link doesnt yank stuff on its last frame (only breaks under tension)
            if (c.breakForce > 0.0f && c.lambda < 0.0f && force > c.breakForce) {
                c.broken = true;
                if (onConstraintBroken) {
                    onConstraintBroken(static_cast<int>(i), force); // dont modify constraints vector inside this callback or everything explodes
                }
                continue;
            }

            Vec2 correction = n * deltaLambda;
            pA.position -= w1 * correction;
            pB.position += w2 * correction; // replaced from w1 because im stupid and broke it with 1 wrong number and it took me FOREVER TO FIND (currently 2:46am)
        }

        for (PointMass& p : particles) {
            if (p.isPinned()) continue;

            Vec2 preClampVel = (p.position - p.prevPosition) / dtSub; // Calculate velocity before clamping

            // Static obstacles first so window walls still win and keep stuff on screen
            Vec2 colliderNormalSum(0.0f, 0.0f);
            int colliderHits = 0;

            for (const CircleCollider& col : circles) {
                resolveCirclePush(p.position, p.radius, col.center, col.radius,
                    colliderNormalSum, colliderHits);
            }

            for (const SegmentCollider& seg : segments) {
                // Find closest point on segment AB clamped to [0, 1] and just treat it like a circle (free capsule collision)
                Vec2 ab = seg.b - seg.a;
                float abLenSq = ab.lengthSquared();
                float t = (abLenSq > 1e-8f) ? ((p.position - seg.a).dot(ab) / abLenSq) : 0.0f;
                if (t < 0.0f) t = 0.0f;
                else if (t > 1.0f) t = 1.0f;

                Vec2 closest = seg.a + ab * t;
                resolveCirclePush(p.position, p.radius, closest, seg.thickness,
                    colliderNormalSum, colliderHits);
            }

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

            // Angled bounce + friction for circles and segments
            if (colliderHits > 0) {
                Vec2 avgNormal = colliderNormalSum.normalised();
                if (avgNormal.lengthSquared() > 0.0f) {
                    float vn = preClampVel.dot(avgNormal);
                    if (vn < 0.0f) {
                        Vec2 vTangent = p.velocity - avgNormal * p.velocity.dot(avgNormal); // surface slide speed
                        if (groundFriction > 0.0f) {
                            vTangent = vTangent * std::exp(-groundFriction * dtSub);
                        }
                        float bounceSpeed = (std::abs(vn) < sleepSpeed) ? 0.0f : -vn * bounce;
                        p.velocity = vTangent + avgNormal * bounceSpeed;
                    }
                }
            }

            if (hitFloor && preClampVel.y > 0.0f) {
                p.velocity.y = (std::abs(preClampVel.y) < sleepSpeed) ? 0.0f : -preClampVel.y * bounce;
                //std::abs(preClampVel.y) < 2.0f * gravity.y * dtSub ? p.velocity.y = 0.0f : p.velocity.y = -preClampVel.y * bounce; // i officially hate this line of code but it works
                if (groundFriction > 0.0f) {
                    p.velocity.x *= std::exp(-groundFriction * dtSub); // floor friction so stuff actually stops sliding
                }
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

    for (PointMass& p : particles) {
        p.acceleration = Vec2(0.0f, 0.0f); // Clear per frame acceleration so forces don't build up
    }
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


