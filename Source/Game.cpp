#include "Game.h"


namespace GameDev2D
{
	Game::Game()
	{
        m_Level = 0;
		m_Loader;

		CreateBlock();

		m_Background = new Sprite("Background");
		
        for (int i = 0; i < BANNER_NUMS; i++)
        {
            if (i == 5)
            {
                std::string n = "Winner";
                m_LevelLeft[i] = new Sprite(n);
                m_LevelRight[i] = new Sprite(n);
            }
            else 
            {
                m_LevelLeft[i] = new Sprite("Level" + std::to_string(i + 1));
                m_LevelRight[i] = new Sprite("Level" + std::to_string(i + 1));
            }
            m_LevelRight[i]->SetAnchor(0.5f, 0.5f);
            m_LevelLeft[i]->SetAnchor(0.5f, 0.5f);
            m_LevelRight[i]->SetPosition(1201.0f,360.0f);
            m_LevelLeft[i]->SetPosition(79.0f, 360.0f);
        }

	}

    Game::~Game()
    {
		for (int i = 0; i < m_Blocks.size(); i++)
		{
			SafeDelete(m_Blocks.at(i));
		}
		m_Blocks.clear();

		SafeDelete(m_Background);

        for (int i = 0; i < BANNER_NUMS; i++)
        {
            SafeDelete(m_LevelLeft[i]);
            SafeDelete(m_LevelRight[i]);
        }

	}

	void Game::Update(double delta)
	{
		for (int i = 0; i < m_Blocks.size(); i++)
			m_Blocks.at(i)->Update(delta);

	}

	void Game::Draw()
	{
		m_Background->Draw();

		for (int i = 0; i < m_Blocks.size(); i++)
			m_Blocks.at(i)->Draw();

		//This draws the banners at the index based opn the level
		m_LevelLeft[m_Level]->Draw();
     	m_LevelRight[m_Level]->Draw();

    }

	void Game::HandleLeftMouseClick(float aMouseX, float aMouseY)
	{

	}

	void Game::HandleRightMouseClick(float aMouseX, float aMouseY)
	{

	}

	void Game::HandleMouseMove(float aMouseX, float aMouseY, float aPreviousX, float aPreviousY)
	{
		
	}

	void Game::HandleKeyPress(Keyboard::Key aKey)
	{
		if (aKey == Keyboard::Spacebar) //If space is pressed
		{

            if (m_Blocks.at(m_Blocks.size() - 1)->GetActive())  //If the current block is active
                m_Blocks.at(m_Blocks.size() - 1)->StopMoving(); //The current block stops moving

                if (m_Blocks.size() < 6)//If the block size is less than 6
                {

                    if (m_Blocks.size() == 1)//This places the first block anywhere
                    {
                        m_Level++;
                        CreateBlock();
                    }

					//This checks if the previous block is in the right spot
                    else if (m_Blocks.at(m_Blocks.size() - 2)->GetBlockPosition() == m_Blocks.at(m_Blocks.size() - 1)->GetBlockPosition())
                    {
                        if (m_Level < 5) //If level is less than 5 it increments
                            m_Level++;

                        if (m_Level < 5) //We don't want to create a block at level 5 so it needed its own if statement
                            CreateBlock();

						if (m_Level == 5) //This stops the main music and plays the victory sound
						{
							m_Loader.StopAudioClip(1);
							m_Loader.PlayAudioClip(3);
						}
                        
                    }
                    else
                        Reset(true);
                }
		}

		if (aKey == Keyboard::R)
		{
			m_Loader.PlayAudioClip(1); //This plays the main music if you happen to have won
			Reset(false); 
		}

	}

	void Game::HandleKeyReleased(Keyboard::Key key)
	{

	}

	//Creates a new block and sets it's position in the vector<>
	void Game::CreateBlock()
	{
		if (!m_Level == 0) //Only want the new block sound to play after the first block
			m_Loader.PlayAudioClip(0);

		Block* m_Block = new Block(m_Level);
		m_Blocks.push_back(m_Block);
	}

	//Resets the level and, plays the strike sound and clears the vector<>
	void Game::Reset(bool playSound)
	{
		m_Level = 0;
		if (playSound) //Onlly plays the reset ssound when you lose
			m_Loader.PlayAudioClip(2);
		for (int i = 0; i < m_Blocks.size(); i++)
		{
			SafeDelete(m_Blocks.at(i));
		}
		m_Blocks.clear();

		CreateBlock();
	}
}