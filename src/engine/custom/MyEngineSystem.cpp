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
    // Read particles by const reference so we don't copy the vector every frame
    for (const PointMass& p : world.getParticles()) {
        // Highlight pinned/static anchor points in red; dynamic particles in white
        if (p.isPinned()) {
            gfx->setDrawColor(SDL_COLOR_RED);
        } else {
            gfx->setDrawColor(SDL_COLOR_WHITE);
        }

        // Convert centre-based physics coordinates into top-left integer pixels for SDL's fillRect
        int x = static_cast<int>(p.position.x - p.radius);
        int y = static_cast<int>(p.position.y - p.radius);
        int size = static_cast<int>(p.radius * 2.0f);

        gfx->fillRect(x, y, size, size);
    }
}
