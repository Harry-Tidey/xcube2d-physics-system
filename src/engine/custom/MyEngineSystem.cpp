#include "MyEngineSystem.h"

void MyEngineSystem::drawTest(std::shared_ptr<GraphicsEngine>gfx) {
	gfx->setDrawColor(SDL_COLOR_RED);//looked like white on my screen, so i made 4 pixels to make it more visible if it was a bug or my high dpi screen, but it was just a single pixel that was hard to see
	gfx->drawPoint(Point2(100, 100));
	gfx->setDrawColor(SDL_COLOR_RED);
	gfx->drawPoint(Point2(101, 100));
	gfx->setDrawColor(SDL_COLOR_RED);
	gfx->drawPoint(Point2(100, 101));
	gfx->setDrawColor(SDL_COLOR_RED);
	gfx->drawPoint(Point2(101, 101));

	gfx->setDrawColor(SDL_COLOR_GREEN);
	gfx->drawLine(Point2(150, 150), Point2(200, 300));
}