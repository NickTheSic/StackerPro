#include "Block.h"

Block::Block(int BlockLevel)
{
    m_BlockPosition = 3;
    m_BlockLevel = BlockLevel;
	m_Sprite = new Sprite("Block");
	m_IsActive = true;

    m_Sprite->SetPositionX(X_VALUES[m_BlockPosition]);
    m_Sprite->SetPositionY(Y_VALUES[m_BlockLevel]);

	m_Timer = new Timer(TIMER_TIMES[BlockLevel]);
}

Block::~Block()
{
	Log::Message("Block Destroyed!");
	SafeDelete(m_Sprite);
	SafeDelete(m_Timer);
}

void Block::Draw()
{
	m_Sprite->Draw();
}

void Block::Update(double delta)
{
	if (m_IsActive)
	{
        int currentPosition = m_BlockPosition % 12; // 0-6 it goes up then 7-12 it goes down

		m_Timer->Update(delta);

		if (m_Timer->IsDone())
		{
			m_Timer->Restart();
			m_BlockPosition++;
			//Log::Message("Blocks Position, y:" + std::to_string(m_Sprite->GetPosition().x));
			//Log::Message("m_BlockPosition: " + std::to_string(m_BlockPosition) + ", Current Position: " + std::to_string(currentPosition));
		}

		if (currentPosition < 7)
		{
			m_Sprite->SetPositionX(X_VALUES[currentPosition]);
			//Log::Message("Blocks Position, y:" + std::to_string(m_Sprite->GetPosition().x));
		}
		else
		{
			m_Sprite->SetPositionX(X_VALUES[12 - currentPosition]);
			//Log::Message("Blocks Position, y:" + std::to_string(m_Sprite->GetPosition().x));
		}
	}

}

bool Block::GetActive()
{
    return m_IsActive;
}

float Block::GetBlockPosition()
{
    return m_Sprite->GetPosition().x;
}

void Block::StopMoving()
{
	m_IsActive = false;
}