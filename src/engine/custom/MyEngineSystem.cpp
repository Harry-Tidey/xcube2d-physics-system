#include "MyEngineSystem.h"
#include <cmath>

namespace {
	constexpr float PI = 3.14159265f;

	// Draws a wireframe circle using XCube2D's built-in drawLine (zero extra asset dependencies)
	void drawWireCircle(std::shared_ptr<GraphicsEngine> gfx, Vec2 center, float radius, int segs = 24) {
		for (int i = 0; i < segs; ++i) {
			float a0 = (2.0f * PI * i) / segs;
			float a1 = (2.0f * PI * (i + 1)) / segs;
			Point2 p0(static_cast<int>(center.x + std::cos(a0) * radius),
				static_cast<int>(center.y + std::sin(a0) * radius));
			Point2 p1(static_cast<int>(center.x + std::cos(a1) * radius),
				static_cast<int>(center.y + std::sin(a1) * radius));
			gfx->drawLine(p0, p1);
		}
	}

	// Maps stress ratio [0..1] smoothly: aqua (0%) -> yellow (50%) -> red (100%)
	SDL_Color tensionToColor(float ratio) {
		if (ratio < 0.0f) ratio = 0.0f;
		if (ratio > 1.0f) ratio = 1.0f;

		if (ratio < 0.5f) {
			float t = ratio * 2.0f;
			return SDL_Color{
				static_cast<Uint8>(t * 255.0f),
				220,
				static_cast<Uint8>((1.0f - t) * 255.0f),
				255
			};
		}
		else {
			float t = (ratio - 0.5f) * 2.0f;
			return SDL_Color{
				255,
				static_cast<Uint8>(220.0f - t * 180.0f),
				static_cast<Uint8>(t * 40.0f),
				255
			};
		}
	}
}

// Forwarders — thin pass-throughs keep MyGame decoupled from PhysicsWorld internals
int MyEngineSystem::addDistanceConstraint(int a, int b, float compliance, float restLength,
	float breakForce, bool tensionOnly) {
	return world.addDistanceConstraint(a, b, compliance, restLength, breakForce, tensionOnly);
}
int MyEngineSystem::addCircleCollider(Vec2 center, float radius) {
	return world.addCircleCollider(center, radius);
}
int MyEngineSystem::addSegmentCollider(Vec2 a, Vec2 b, float thickness) {
	return world.addSegmentCollider(a, b, thickness);
}
int MyEngineSystem::createRope(Vec2 start, Vec2 end, int segments, float compliance,
	float breakForce, bool pinStart, bool pinEnd, float nodeMass) {
	return world.createRope(start, end, segments, compliance, breakForce, pinStart, pinEnd, nodeMass);
}
int MyEngineSystem::createCloth(Vec2 topLeft, int cols, int rows, float spacing,
	float compliance, float breakForce) {
	return world.createCloth(topLeft, cols, rows, spacing, compliance, breakForce);
}
int MyEngineSystem::createSoftBox(Vec2 center, float width, float height, int cols, int rows,
	float compliance) {
	return world.createSoftBox(center, width, height, cols, rows, compliance);
}
void MyEngineSystem::setOnConstraintBroken(std::function<void(int, float)> callback) {
	world.setOnConstraintBroken(std::move(callback));
}
void MyEngineSystem::clearWorld() { world.clear(); }
// Thin pass-throughs so MyGame never includes or mutates PhysicsWorld directly
int MyEngineSystem::findNearestParticle(Vec2 pos, float maxRadius, bool dynamicOnly) const {
	return world.findNearestParticle(pos, maxRadius, dynamicOnly);
}
void MyEngineSystem::startDrag(int particleIndex, Vec2 target) {
	world.startDrag(particleIndex, target);
}
void MyEngineSystem::updateDrag(Vec2 target) {
	world.updateDrag(target);
}
void MyEngineSystem::endDrag() {
	world.endDrag();
}
int MyEngineSystem::cutConstraintsAlongSegment(Vec2 start, Vec2 end, float hitRadius) {
	return world.cutConstraintsAlongSegment(start, end, hitRadius);
}

MyEngineSystem::MyEngineSystem() {}

MyEngineSystem::~MyEngineSystem() {}

void MyEngineSystem::initBounds(float width, float height) {
    world.setBounds(width, height);
}

int MyEngineSystem::addParticle(Vec2 pos, float mass, float radius) {
    return world.addParticle(pos, mass, radius);
}

void MyEngineSystem::step(float dt) {
    world.step(dt);
}

void MyEngineSystem::debugRender(std::shared_ptr<GraphicsEngine> gfx) {
    const std::vector<PointMass>& pts = world.getParticles();

    gfx->setDrawColor(SDL_COLOR_AQUA);
    for (const DistanceConstraint& c : world.getConstraints()) {
        if (c.broken) continue;
        Point2 pA(static_cast<int>(pts[c.a].position.x), static_cast<int>(pts[c.a].position.y));
        Point2 pB(static_cast<int>(pts[c.b].position.x), static_cast<int>(pts[c.b].position.y));
        gfx->drawLine(pA, pB);
    }

    for (const PointMass& p : pts) {
        if (p.isPinned()) {
            gfx->setDrawColor(SDL_COLOR_RED);
        }
        else {
            gfx->setDrawColor(SDL_COLOR_WHITE);
        }

        int x = static_cast<int>(p.position.x - p.radius);
        int y = static_cast<int>(p.position.y - p.radius);
        int size = static_cast<int>(p.radius * 2.0f);

        gfx->fillRect(x, y, size, size);
    }

	gfx->setDrawColor(SDL_Color{ 140, 140, 160, 255 });
	for (const CircleCollider& col : world.getCircles()) {
		drawWireCircle(gfx, col.center, col.radius);
	}

	for (const SegmentCollider& seg : world.getSegments()) {
		Vec2 dir = (seg.b - seg.a).normalised();
		Vec2 perp(-dir.y, dir.x); // Rotate direction 90 degrees for edge thickness

		Vec2 aTop = seg.a + perp * seg.thickness;
		Vec2 bTop = seg.b + perp * seg.thickness;
		Vec2 aBot = seg.a - perp * seg.thickness;
		Vec2 bBot = seg.b - perp * seg.thickness;

		gfx->drawLine(Point2(static_cast<int>(aTop.x), static_cast<int>(aTop.y)),
			Point2(static_cast<int>(bTop.x), static_cast<int>(bTop.y)));
		gfx->drawLine(Point2(static_cast<int>(aBot.x), static_cast<int>(aBot.y)),
			Point2(static_cast<int>(bBot.x), static_cast<int>(bBot.y)));
		drawWireCircle(gfx, seg.a, seg.thickness, 16);
		drawWireCircle(gfx, seg.b, seg.thickness, 16);
	}

	// 5. Draw active mouse grab tether so you can see exactly which node is held and how hard you pull
	int dragIdx = world.getDraggedIndex();
	if (dragIdx >= 0 && dragIdx < static_cast<int>(pts.size())) {
		Vec2 target = world.getDragTarget();
		gfx->setDrawColor(SDL_COLOR_GREEN);
		gfx->drawLine(
			Point2(static_cast<int>(pts[dragIdx].position.x), static_cast<int>(pts[dragIdx].position.y)),
			Point2(static_cast<int>(target.x), static_cast<int>(target.y))
		);
	}

	//for (const DistanceConstraint& c : world.getConstraints()) {
	//	if (c.broken) continue;
	//
	//	if (c.breakForce > 0.0f) {
	//		gfx->setDrawColor(tensionToColor(c.lastForce / c.breakForce));
	//	}
	//	else {
	//		gfx->setDrawColor(SDL_Color{ 0, 220, 255, 255 });
	//	}
	//
	//	Point2 pA(static_cast<int>(pts[c.a].position.x), static_cast<int>(pts[c.a].position.y));
	//	Point2 pB(static_cast<int>(pts[c.b].position.x), static_cast<int>(pts[c.b].position.y));
	//	gfx->drawLine(pA, pB);
	//}
	//
	//for (const PointMass& p : pts) {
	//	gfx->setDrawColor(p.isPinned() ? SDL_COLOR_RED : SDL_COLOR_WHITE);
	//	int x = static_cast<int>(p.position.x - p.radius);
	//	int y = static_cast<int>(p.position.y - p.radius);
	//	int size = static_cast<int>(p.radius * 2.0f);
	//	gfx->fillRect(x, y, size, size);
	//}
}

//int MyEngineSystem::addDistanceConstraint(int a, int b, float compliance, float restLength, float breakForce, bool tensionOnly) {
//    return world.addDistanceConstraint(a, b, compliance, restLength, breakForce, tensionOnly);
//}

