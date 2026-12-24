#include "MyGame.h"
#include <iostream>

MyGame::MyGame() : AbstractGame() {
    TTF_Font * font = ResourceManager::loadFont("res/fonts/arial.ttf", 72);
    gfx->useFont(font);
    gfx->setVerticalSync(true);

    Dimension2i winSize = gfx->getCurrentWindowSize();

    mySystem->initBounds(static_cast<float>(winSize.w), static_cast<float>(winSize.h));

    // Hook a decoupled break callback — proof that MyGame reacts to snaps without touching physics/
    mySystem->setOnConstraintBroken([](int idx, float force) {
        std::cout << "Link #" << idx << " snapped at force " << force << "!\n";
        });

    // ZONE 1 (Top-Left): Hanging cloth sheet with 2-hop bend skip-links
    mySystem->createCloth(Vec2(50.0f, 60.0f), 9, 7, 24.0f, 0.0005f, 0.0f);

    // ZONE 2 (Bottom-Left): Breakable rope bridge overloaded by a heavy 8 kg ball
    // Static weight of 8 kg ball = 8 * 980 = 7840. Shallow sag multiplies bridge tension,
    // so breakForce = 22000 lets links shift aqua -> yellow -> red before snapping on dynamic load.
    int bridgeStart = mySystem->createRope(Vec2(80.0f, 410.0f), Vec2(420.0f, 410.0f),
        10, 0.0005f, 22000.0f, true, true, 0.3f);
    int midNode = bridgeStart + 5;
    int heavyBall = mySystem->addParticle(Vec2(250.0f, 435.0f), 8.0f, 12.0f);
    mySystem->addDistanceConstraint(midNode, heavyBall, 0.0f, 25.0f, 0.0f, true);

    // ZONE 3 (Right): Squishy 3x3 cross-braced soft box dropping onto a tilted ramp -> round bumper
    mySystem->createSoftBox(Vec2(660.0f, 90.0f), 90.0f, 90.0f, 3, 3, 0.0008f);
    mySystem->addSegmentCollider(Vec2(760.0f, 220.0f), Vec2(480.0f, 340.0f), 10.0f);
    mySystem->addCircleCollider(Vec2(480.0f, 470.0f), 34.0f);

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