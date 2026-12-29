#include "MyGame.h"
#include <iostream>

void MyGame::setupScene() {
	mySystem->clearWorld();

	// Reset per-scene UI and tracking flags whenever a preset loads or resets
	breached = false;
	snapCount = 0;
	activeDragIdx = -1;
	breachCoreIdx = -1;
	lastSnapText.clear();

	Dimension2i winSize = gfx->getCurrentWindowSize();
	mySystem->initBounds(static_cast<float>(winSize.w), static_cast<float>(winSize.h));

	// Decoupled break callback: physics notifies MyGame without knowing about HUD or console.
	// Capturing [this] is safe because MyGame owns mySystem and step() only runs while MyGame lives.
	mySystem->setOnConstraintBroken([this](int idx, float force) {
		++snapCount;
		lastSnapText = "Link #" + std::to_string(idx) + " snapped (F=" + std::to_string(static_cast<int>(force)) + ")";
		std::cout << lastSnapText << "\n";
		});

	if (activePreset == 1) {
		// PRESET 1: Showcase (solar banner, weak-link bridge + heavy core, soft pod + ramp/bumper)
		mySystem->createCloth(Vec2(50.0f, 65.0f), 9, 7, 24.0f, 0.0005f, 0.0f);

		// Record index before createRope so we can lower breakForce on link #4 as an intentional weak point
		int firstCon = static_cast<int>(mySystem->getConstraints().size());
		int bridgeStart = mySystem->createRope(Vec2(80.0f, 410.0f), Vec2(420.0f, 410.0f),
			10, 0.0005f, 45000.0f, true, true, 0.3f);
		// Verified: survives initial drop shock (~22.2k peak) and snaps cleanly when dragged down (~23.2k+)
		mySystem->setConstraintBreakForce(firstCon + 4, 23000.0f);

		int heavyBall = mySystem->addParticle(Vec2(250.0f, 435.0f), 8.0f, 14.0f);
		mySystem->addDistanceConstraint(bridgeStart + 5, heavyBall, 0.0f, 25.0f, 0.0f, true);

		mySystem->createSoftBox(Vec2(660.0f, 110.0f), 90.0f, 90.0f, 3, 3, 0.0008f);
		mySystem->addSegmentCollider(Vec2(760.0f, 240.0f), Vec2(480.0f, 360.0f), 10.0f, LAYER_SOLID);
		mySystem->addCircleCollider(Vec2(480.0f, 485.0f), 34.0f, LAYER_SOLID);
	}
	else if (activePreset == 2) {
		// PRESET 2: Cut-to-Breach (proves collision layer/mask bitmasks visually)
		int ropeStart = mySystem->createRope(Vec2(220.0f, 70.0f), Vec2(220.0f, 175.0f),
			4, 0.0002f, 0.0f, true, false, 0.4f);
		breachCoreIdx = mySystem->addParticle(Vec2(220.0f, 200.0f), 8.0f, 16.0f);
		mySystem->addDistanceConstraint(ropeStart + 4, breachCoreIdx, 0.0f, 25.0f, 0.0f, true);
		for (int i = ropeStart; i <= breachCoreIdx; ++i) {
			mySystem->setParticleCollisionFilter(i, LAYER_SOLID, LAYER_SOLID);
		}

		// Decoy soft-box pod collides with BOTH Layer 1 and Layer 2 -> rests on top of the barrier
		int boxStart = mySystem->createSoftBox(Vec2(580.0f, 130.0f), 70.0f, 70.0f, 3, 3, 0.0008f);
		for (int i = boxStart; i < boxStart + 9; ++i) {
			mySystem->setParticleCollisionFilter(i, LAYER_SOLID | LAYER_GRATE, LAYER_SOLID | LAYER_GRATE);
		}

		// Magenta selective barrier (Layer 2) across the middle, plus solid ramp (Layer 1) feeding targetZone
		mySystem->addSegmentCollider(Vec2(90.0f, 320.0f), Vec2(710.0f, 320.0f), 8.0f, LAYER_GRATE);
		mySystem->addSegmentCollider(Vec2(140.0f, 410.0f), Vec2(460.0f, 520.0f), 10.0f, LAYER_SOLID);
	}
	else {
		// PRESET 3: Stress Lab (twin sails, long rigid chain, paired soft pods)
		mySystem->createCloth(Vec2(40.0f, 70.0f), 7, 6, 22.0f, 0.0005f, 0.0f);
		mySystem->createCloth(Vec2(610.0f, 70.0f), 7, 6, 22.0f, 0.0005f, 50000.0f);

		int chainStart = mySystem->createRope(Vec2(400.0f, 75.0f), Vec2(560.0f, 75.0f),
			10, 0.0f, 0.0f, true, false, 0.5f);
		int bob = mySystem->addParticle(Vec2(585.0f, 75.0f), 6.0f, 14.0f);
		mySystem->addDistanceConstraint(chainStart + 10, bob, 0.0f, 25.0f, 0.0f, true);

		mySystem->createSoftBox(Vec2(270.0f, 170.0f), 72.0f, 72.0f, 3, 3, 0.0008f);
		mySystem->createSoftBox(Vec2(320.0f, 310.0f), 72.0f, 72.0f, 3, 3, 0.0000f);
		mySystem->addCircleCollider(Vec2(400.0f, 470.0f), 36.0f, LAYER_SOLID);
		mySystem->addSegmentCollider(Vec2(140.0f, 430.0f), Vec2(280.0f, 510.0f), 9.0f, LAYER_SOLID);
		mySystem->addSegmentCollider(Vec2(660.0f, 430.0f), Vec2(520.0f, 510.0f), 9.0f, LAYER_SOLID);
	}
}
MyGame::MyGame() : AbstractGame() {
	// Load custom font at HUD size (adjust 16->18 if Edgecraft looks small on your display)
	TTF_Font* font = ResourceManager::loadFont("res/fonts/Iceland-Regular.ttf", 24);
	gfx->useFont(font);
	gfx->setVerticalSync(true);

	bgTexture = ResourceManager::loadTexture("res/assets/Green_Nebula_06-1024x1024.png", SDL_Color{ 255, 255, 255, 255 });

	// Load and loop background music (-1 = infinite loop in AudioEngine::playMP3)
	bgMusic = ResourceManager::loadMP3("res/assets/Battle Theme IV.mp3");
	sfx->playMP3(bgMusic, -1);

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
		int picked = mySystem->findNearestParticle(mousePos, 28.0f, true);
		if (picked != -1) {
			mySystem->startDrag(picked, mousePos);
			activeDragIdx = picked;
		}
	}
	else if (leftDown && wasLeftDown) {
		mySystem->updateDrag(mousePos);
	}
	else if (!leftDown && wasLeftDown) {
		mySystem->endDrag();
		activeDragIdx = -1;
	}

	// Right Mouse Button: Click or Swipe to Cut Constraints
	bool rightDown = eventSystem->isPressed(Mouse::BTN_RIGHT);
	if (rightDown) {
		Vec2 swipeStart = wasRightDown
			? Vec2(static_cast<float>(prevMousePos.x), static_cast<float>(prevMousePos.y))
			: mousePos;
		mySystem->cutConstraintsAlongSegment(swipeStart, mousePos, 6.0f);
	}

	// Spacebar: Reset current preset
	bool spaceDown = eventSystem->isPressed(Key::SPACE);
	if (spaceDown && !wasSpaceDown) {
		setupScene();
	}

	// UP/DOWN: Halve or double subSteps (1, 2, 4, 8, 16) to demonstrate XPBD stiffness stability live
	bool upDown = eventSystem->isPressed(Key::UP);
	if (upDown && !wasUpDown) {
		int next = mySystem->getSubSteps() * 2;
		mySystem->setSubSteps((next > 16) ? 16 : next);
	}
	bool downDown = eventSystem->isPressed(Key::DOWN);
	if (downDown && !wasDownDown) {
		int next = mySystem->getSubSteps() / 2;
		mySystem->setSubSteps((next < 1) ? 1 : next);
	}

	// Read F1 and 1/2/3 via SDL3 keyboard state (returns const bool* in SDL3) to avoid editing EventEngine.h
	const bool* keys = SDL_GetKeyboardState(nullptr);
	bool f1Down = keys[SDL_SCANCODE_F1];
	bool k1Down = keys[SDL_SCANCODE_1];
	bool k2Down = keys[SDL_SCANCODE_2];
	bool k3Down = keys[SDL_SCANCODE_3];

	if (f1Down && !wasF1Down) showDebug = !showDebug;
	if (k1Down && !was1Down) { activePreset = 1; setupScene(); }
	if (k2Down && !was2Down) { activePreset = 2; setupScene(); }
	if (k3Down && !was3Down) { activePreset = 3; setupScene(); }

	// Save state for next frame's edge detection
	wasLeftDown = leftDown;
	wasRightDown = rightDown;
	wasSpaceDown = spaceDown;
	wasUpDown = upDown;
	wasDownDown = downDown;
	wasF1Down = f1Down;
	was1Down = k1Down;
	was2Down = k2Down;
	was3Down = k3Down;
	prevMousePos = mousePt;
}

void MyGame::update() {
	mySystem->step(1.0f / 60.0f);

	// Preset 2 objective: detect when the heavy core enters the golden target gate
	if (activePreset == 2 && !breached && breachCoreIdx >= 0) {
		const auto& pts = mySystem->getParticles();
		if (breachCoreIdx < static_cast<int>(pts.size())) {
			const PointMass& core = pts[breachCoreIdx];
			bool hit = (core.position.x + core.radius >= targetZone.x &&
				core.position.x - core.radius <= targetZone.x + targetZone.w &&
				core.position.y + core.radius >= targetZone.y &&
				core.position.y - core.radius <= targetZone.y + targetZone.h);
			if (hit) breached = true;
		}
	}
}

void MyGame::render() {
	Dimension2i winSize = gfx->getCurrentWindowSize();

	// 1. Draw nebula background (centre-crop 1024x1024 cleanly when window <= 1024, else scale to fit)
	if (bgTexture) {
		SDL_Rect dst = { 0, 0, winSize.w, winSize.h };
		if (winSize.w <= 1024 && winSize.h <= 1024) {
			SDL_Rect src = { (1024 - winSize.w) / 2, (1024 - winSize.h) / 2, winSize.w, winSize.h };
			gfx->drawTexture(bgTexture, &src, &dst);
		}
		else {
			gfx->drawTexture(bgTexture, nullptr, &dst);
		}
	}

	// 2. Preset 2 target zone beacon (drawn behind particles so the core visually enters it)
	if (activePreset == 2) {
		gfx->setDrawColor(breached ? SDL_Color{ 255, 220, 60, 130 } : SDL_Color{ 255, 190, 40, 65 });
		gfx->fillRect(&targetZone);
		gfx->setDrawColor(SDL_Color{ 255, 215, 70, 255 });
		gfx->drawRect(&targetZone);
	}

	// 3. Debug Mode (F1): dim backdrop slightly so aqua/yellow/red stress lines stay legible
	if (showDebug) {
		gfx->setDrawColor(SDL_Color{ 0, 0, 0, 145 });
		gfx->fillRect(0, 0, winSize.w, winSize.h);
		mySystem->debugRender(gfx);
		return;
	}

	// 4. Game View (high-contrast colours chosen to stand out against the green nebula)
	const auto& pts = mySystem->getParticles();

	// Static circle bumpers (cool metallic slate)
	gfx->setDrawColor(SDL_Color{ 170, 185, 205, 255 });
	for (const CircleCollider& col : mySystem->getCircles()) {
		Point2 c(static_cast<int>(col.center.x), static_cast<int>(col.center.y));
		gfx->drawCircle(c, col.radius);
		gfx->drawCircle(c, col.radius - 3.0f);
	}

	// Static capsule ramps; Layer 2 selective barriers glow magenta so bitmask filtering is obvious
	for (const SegmentCollider& seg : mySystem->getSegments()) {
		bool isGrate = (seg.collisionLayer & LAYER_GRATE) != 0u;
		gfx->setDrawColor(isGrate ? SDL_Color{ 255, 80, 190, 255 } : SDL_Color{ 175, 190, 210, 255 });

		Vec2 dir = (seg.b - seg.a).normalised();
		Vec2 perp(-dir.y, dir.x); // 90-degree normal offsets the outer rails by collider thickness
		Vec2 aTop = seg.a + perp * seg.thickness;
		Vec2 bTop = seg.b + perp * seg.thickness;
		Vec2 aBot = seg.a - perp * seg.thickness;
		Vec2 bBot = seg.b - perp * seg.thickness;

		gfx->drawLine(Point2(static_cast<int>(aTop.x), static_cast<int>(aTop.y)),
			Point2(static_cast<int>(bTop.x), static_cast<int>(bTop.y)));
		gfx->drawLine(Point2(static_cast<int>(aBot.x), static_cast<int>(aBot.y)),
			Point2(static_cast<int>(bBot.x), static_cast<int>(bBot.y)));
		gfx->drawCircle(Point2(static_cast<int>(seg.a.x), static_cast<int>(seg.a.y)), seg.thickness);
		gfx->drawCircle(Point2(static_cast<int>(seg.b.x), static_cast<int>(seg.b.y)), seg.thickness);
	}

	// Constraint links: unbreakable cables/frames in warm ivory/silver, breakable links in amber/gold
	for (const DistanceConstraint& c : mySystem->getConstraints()) {
		if (c.broken) continue;

		if (c.breakForce > 0.0f) {
			float ratio = c.lastForce / c.breakForce;
			gfx->setDrawColor(ratio > 0.55f ? SDL_Color{ 255, 95, 70, 255 } : SDL_Color{ 255, 200, 90, 255 });
		}
		else {
			gfx->setDrawColor(c.tensionOnly ? SDL_Color{ 225, 232, 245, 255 } : SDL_Color{ 240, 175, 75, 255 });
		}

		gfx->drawLine(
			Point2(static_cast<int>(pts[c.a].position.x), static_cast<int>(pts[c.a].position.y)),
			Point2(static_cast<int>(pts[c.b].position.x), static_cast<int>(pts[c.b].position.y))
		);
	}

	// Particles drawn on top: gold pins, orange-rimmed heavy cores (invMass <= 0.25 -> mass >= 4 kg), silver nodes
	for (const PointMass& p : pts) {
		int x = static_cast<int>(p.position.x - p.radius);
		int y = static_cast<int>(p.position.y - p.radius);
		int size = static_cast<int>(p.radius * 2.0f);

		if (p.isPinned()) {
			gfx->setDrawColor(SDL_Color{ 255, 195, 50, 255 });
			gfx->fillRect(x, y, size, size);
		}
		else if (p.invMass <= 0.25f) {
			gfx->setDrawColor(SDL_Color{ 45, 52, 68, 255 });
			gfx->fillRect(x, y, size, size);
			gfx->setDrawColor(SDL_Color{ 255, 145, 55, 255 });
			gfx->drawRect(x, y, size, size);
		}
		else {
			gfx->setDrawColor(SDL_Color{ 235, 240, 250, 255 });
			gfx->fillRect(x, y, size, size);
		}
	}

	// Active mouse drag tether drawn last so you can always see what is held
	if (activeDragIdx >= 0 && activeDragIdx < static_cast<int>(pts.size())) {
		gfx->setDrawColor(SDL_Color{ 255, 235, 90, 255 });
		gfx->drawLine(
			Point2(static_cast<int>(pts[activeDragIdx].position.x), static_cast<int>(pts[activeDragIdx].position.y)),
			prevMousePos
		);
	}
}

void MyGame::renderUI() {
	Dimension2i winSize = gfx->getCurrentWindowSize();

	// Count intact/broken links directly from read-only getter for live HUD telemetry
	const auto& cons = mySystem->getConstraints();
	int brokenCount = 0;
	for (const DistanceConstraint& c : cons) {
		if (c.broken) ++brokenCount;
	}

	// Semi-transparent top bar keeps text readable over the bright parts of the nebula
	gfx->setDrawColor(SDL_Color{ 8, 12, 18, 175 });
	gfx->fillRect(0, 0, winSize.w, 48);

	std::string line1 = "Preset " + std::to_string(activePreset)
		+ " | FPS: " + std::to_string(gfx->getAverageFPS())
		+ " | SubSteps: " + std::to_string(mySystem->getSubSteps())
		+ " | Nodes: " + std::to_string(mySystem->getParticles().size())
		+ " | Broken: " + std::to_string(brokenCount)
		+ (showDebug ? " [DEBUG]" : " [GAME]");

	std::string line2 = "LMB: Drag | RMB: Cut | SPACE: Reset | 1-3: Presets | UP/DN: SubSteps | F1: Debug";

	gfx->setDrawColor(SDL_Color{ 235, 242, 250, 255 });
	gfx->drawText(line1, 10, 1);
	gfx->setDrawColor(SDL_Color{ 185, 200, 215, 255 });
	gfx->drawText(line2, 10, 23);

	// Show last callback snap message at the bottom left
	if (!lastSnapText.empty()) {
		gfx->setDrawColor(SDL_Color{ 255, 110, 80, 255 });
		gfx->drawText(lastSnapText, 10, winSize.h - 28);
	}

	// Preset 2 contextual status message
	if (activePreset == 2) {
		if (breached) {
			gfx->setDrawColor(SDL_Color{ 255, 225, 70, 255 });
			gfx->drawText("TARGET BREACHED! (SPACE to reset)", 220, 62);
		}
		else {
			gfx->setDrawColor(SDL_Color{ 255, 115, 205, 255 });
			gfx->drawText("Cut the left tether - core bypasses Layer 2 barrier", 170, 62);
		}
	}
}