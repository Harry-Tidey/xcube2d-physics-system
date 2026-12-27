#include "MyGame.h"
#include <iostream>


void MyGame::setupScene() { // Resets the world and builds the 3-zone showcase scene (called on startup and on SPACE)
	mySystem->clearWorld();

	Dimension2i winSize = gfx->getCurrentWindowSize();
	mySystem->initBounds(static_cast<float>(winSize.w), static_cast<float>(winSize.h));

	// Fires whenever a constraint snaps under excessive tension
	mySystem->setOnConstraintBroken([](int idx, float force) {
		std::cout << "Link #" << idx << " snapped at force " << force << "!\n";
		});

	// ZONE 1 (Top-Left): Hanging cloth sheet with 2-hop bend skip-links
	mySystem->createCloth(Vec2(50.0f, 60.0f), 9, 7, 24.0f, 0.0005f, 0.0f);

	// ZONE 2 (Bottom-Left): Breakable bridge overloaded by a heavy 8 kg ball
	int bridgeStart = mySystem->createRope(Vec2(80.0f, 410.0f), Vec2(420.0f, 410.0f),
		10, 0.0005f, 40000.0f, true, true, 0.3f);
	int midNode = bridgeStart + 5;
	int heavyBall = mySystem->addParticle(Vec2(250.0f, 435.0f), 8.0f, 12.0f);
	mySystem->addDistanceConstraint(midNode, heavyBall, 0.0f, 25.0f, 0.0f, true);

	// ZONE 3 (Right): Squishy 3x3 cross-braced soft box dropping onto a tilted ramp -> round bumper
	mySystem->createSoftBox(Vec2(660.0f, 90.0f), 90.0f, 90.0f, 3, 3, 0.0008f);
	mySystem->addSegmentCollider(Vec2(760.0f, 220.0f), Vec2(480.0f, 340.0f), 10.0f);
	mySystem->addCircleCollider(Vec2(480.0f, 470.0f), 34.0f);
}
MyGame::MyGame() : AbstractGame() {
	TTF_Font* font = ResourceManager::loadFont("res/fonts/arial.ttf", 72);
	gfx->useFont(font);
	gfx->setVerticalSync(true);

	setupScene();
}



MyGame::~MyGame() {
	
}

void MyGame::handleKeyEvents() {
	Point2 mousePt = eventSystem->getMousePos();
	Vec2 mousePos(static_cast<float>(mousePt.x), static_cast<float>(mousePt.y));

	// Left Mouse Button: Grab, Drag & Fling
	bool leftDown = eventSystem->isPressed(Mouse::BTN_LEFT);
	if (leftDown && !wasLeftDown) {
		// Edge: button just pressed, pick closest dynamic node within 28 px
		int picked = mySystem->findNearestParticle(mousePos, 28.0f, true);
		if (picked != -1) {
			mySystem->startDrag(picked, mousePos);
		}
	}
	else if (leftDown && wasLeftDown) {
		// Held, pull grabbed node toward current cursor position
		mySystem->updateDrag(mousePos);
	}
	else if (!leftDown && wasLeftDown) {
		// Edge: button just released let go while preserving velocity so it flings
		mySystem->endDrag();
	}

	// Right Mouse Button: Click or Swipe to Cut Constraints
	bool rightDown = eventSystem->isPressed(Mouse::BTN_RIGHT);
	if (rightDown) {
		// On the first frame of a click, pass (mousePos, mousePos) so we don't accidentally slice a line between wherever the mouse happened to be last frame and now.
		Vec2 swipeStart = wasRightDown
			? Vec2(static_cast<float>(prevMousePos.x), static_cast<float>(prevMousePos.y))
			: mousePos;
		mySystem->cutConstraintsAlongSegment(swipeStart, mousePos, 6.0f);
	}

	// --- Spacebar: Instant Scene Reset ---
	bool spaceDown = eventSystem->isPressed(Key::SPACE);
	if (spaceDown && !wasSpaceDown) {
		setupScene();
	}

	// Record current state for next frame's edge detection
	wasLeftDown = leftDown;
	wasRightDown = rightDown;
	wasSpaceDown = spaceDown;
	prevMousePos = mousePt;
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