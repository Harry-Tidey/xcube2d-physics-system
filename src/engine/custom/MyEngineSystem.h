#ifndef __MY_ENGINE_H__
#define __MY_ENGINE_H__

#include "../EngineCommon.h"
#include "../GraphicsEngine.h"

class MyEngineSystem {
	friend class XCube2Engine;
	private:

	public:
		void drawTest(std::shared_ptr<GraphicsEngine> gfx); //a quick test function to draw something on the screen using the graphics engine
};

#endif