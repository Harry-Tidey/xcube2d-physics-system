#ifndef __TEST_GAME_H__
#define __TEST_GAME_H__

#include "../engine/AbstractGame.h"


class MyGame : public AbstractGame {
	private:
private:
	// Rebuilds the active preset scene (called at startup, on SPACE, and on 1/2/3)
	void setupScene();

	// Core game loop overrides required by AbstractGame
	void handleKeyEvents();
	void update();
	void render();
	void renderUI();

	// Loaded media assets (owned/freed by ResourceManager)
	SDL_Texture* bgTexture = nullptr;
	MIX_Audio* bgMusic = nullptr;

	// Collision bitmask layers: Layer 1 hits everything standard; Layer 2 is the selective barrier in Preset 2
	static constexpr uint32_t LAYER_SOLID = 1u << 0;
	static constexpr uint32_t LAYER_GRATE = 1u << 1;

	// Active view / demo state
	int activePreset = 1;       // 1 = Showcase, 2 = Cut-to-Breach (bitmask demo), 3 = Stress Lab
	bool showDebug = false;     // Toggled with F1 (swaps Game View <-> XPBD stress view)
	bool breached = false;      // Preset 2 win flag when the heavy core reaches the target gate
	int snapCount = 0;          // Incremented by onConstraintBroken callback
	int activeDragIdx = -1;     // Tracks grabbed node so Game View can draw a tether line
	int breachCoreIdx = -1;     // Particle index of Preset 2's heavy payload core
	std::string lastSnapText;   // Displayed briefly in HUD after a tension overload snap

	// Preset 2 target zone rectangle (in 800x600 window coordinates)
	SDL_Rect targetZone = { 500, 500, 96, 76 };

	// Previous-frame input state for single-press edge detection (press vs hold vs release)
	bool wasLeftDown = false;
	bool wasRightDown = false;
	bool wasSpaceDown = false;
	bool wasUpDown = false;
	bool wasDownDown = false;
	bool wasF1Down = false;
	bool was1Down = false;
	bool was2Down = false;
	bool was3Down = false;
	Point2 prevMousePos;
	public:
        MyGame();
		~MyGame();
};

#endif