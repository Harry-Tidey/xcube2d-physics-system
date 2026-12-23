#include "MyEngineSystem.h"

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
}

int MyEngineSystem::addDistanceConstraint(int a, int b, float compliance, float restLength) {
    return world.addDistanceConstraint(a, b, compliance, restLength);
}