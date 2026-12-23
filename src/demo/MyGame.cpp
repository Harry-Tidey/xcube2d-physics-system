#include "MyGame.h"

MyGame::MyGame() : AbstractGame() {
    TTF_Font * font = ResourceManager::loadFont("res/fonts/arial.ttf", 72);
    gfx->useFont(font);
    gfx->setVerticalSync(true);

    Dimension2i winSize = gfx->getCurrentWindowSize();

    mySystem->initBounds(static_cast<float>(winSize.w), static_cast<float>(winSize.h));

    // Left: rigid 6-link swinging chain (compliance = 0.0f)
    int prev = mySystem->addParticle(Vec2(250.0f, 120.0f), 0.0f, 7.0f); // Pinned red anchor
    for (int i = 1; i <= 6; ++i) {
        int curr = mySystem->addParticle(Vec2(250.0f + i * 40.0f, 120.0f), 1.0f, 5.0f);
        mySystem->addDistanceConstraint(prev, curr, 0.0f);
        prev = curr;
    }

    // Right: stretchy bungee cord (compliance = 0.05f, rest length auto = 80 px)
    int bungeeTop = mySystem->addParticle(Vec2(580.0f, 120.0f), 0.0f, 7.0f);
    int bungeeBob = mySystem->addParticle(Vec2(580.0f, 200.0f), 1.0f, 8.0f);
    mySystem->addDistanceConstraint(bungeeTop, bungeeBob, 0.05f);

}

MyGame::~MyGame() {
	
}

void MyGame::handleKeyEvents() {

}

void MyGame::update() {
	mySystem->step(1.0f / 60.0f); // Step the physics simulation with a fixed time step
}

void MyGame::render() {
	//mySystem->drawTest(gfx); twas a test
	mySystem->debugRender(gfx);
}

void MyGame::renderUI() {

}