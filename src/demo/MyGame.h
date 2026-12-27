#ifndef __TEST_GAME_H__
#define __TEST_GAME_H__

#include "../engine/AbstractGame.h"


class MyGame : public AbstractGame {
	private:
		// Rebuilds the test scene both at startup and whenever SPACE is pressed
		void setupScene();

		/* GAMEPLAY */

		void handleKeyEvents();
		void update();
		void render();
		void renderUI();
		// Previous-frame input state for edge detection (press vs hold vs release)
		bool wasLeftDown = false;
		bool wasRightDown = false;
		bool wasSpaceDown = false;
		Point2 prevMousePos;
	public:
        MyGame();
		~MyGame();
};

#endif