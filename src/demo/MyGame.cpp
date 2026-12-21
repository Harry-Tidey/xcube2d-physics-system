#include "MyGame.h"

MyGame::MyGame() : AbstractGame() {
    TTF_Font * font = ResourceManager::loadFont("res/fonts/arial.ttf", 72);
    gfx->useFont(font);
    gfx->setVerticalSync(true);

    Dimension2i winSize = gfx->getCurrentWindowSize();

    mySystem->initBounds(static_cast<float>(winSize.w), static_cast<float>(winSize.h));

	mySystem->addParticle(Vec2(400.0f, 300.0f), 0.0f, 8.0f);// Add a static particle
	mySystem->addParticle(Vec2(500.0f, 440.0f), 1.0f, 6.0f);
	mySystem->addParticle(Vec2(550.0f, 250.0f), 1.0f, 6.0f);// Add a dynamic particles
	mySystem->addParticle(Vec2(240.0f, 300.0f), 1.0f, 6.0f);
	mySystem->addParticle(Vec2(300.0f, 400.0f), 1.0f, 6.0f);
	mySystem->addParticle(Vec2(140.0f, 100.0f), 1.0f, 6.0f);
	mySystem->addParticle(Vec2(400.0f, 200.0f), 1.0f, 6.0f);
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