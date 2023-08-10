#pragma once

#include "Constants.h"
#include "Timer.h"
#include <GameDev2D.h>

using namespace GameDev2D;

class Block
{
public:
	Block(int BlockLevel);
	~Block();

	void Draw();
	void Update(double delta);

	void StopMoving();

    bool GetActive();
	float GetBlockPosition(); //Returns the m_Block Position


private:

    int m_BlockLevel;
    int m_BlockPosition;

    bool m_IsActive;
	Sprite* m_Sprite;
	Timer* m_Timer;

};