#pragma once

#include <GameDev2D.h>
#include "AssetLoading.h"
#include "Block.h"

namespace GameDev2D
{
	//Class definition
	class Game
	{
	public:
		Game();  //Constructor
		~Game(); //Destructor

		//Write game logic in the Update method
		void Update(double delta);

		//Render game objects in the Draw method
		void Draw();

		//Input methods
		void HandleLeftMouseClick(float mouseX, float mouseY);
		void HandleRightMouseClick(float mouseX, float mouseY);
		void HandleMouseMove(float mouseX, float mouseY, float previousX, float previousY);
		void HandleKeyPress(Keyboard::Key key);
		void HandleKeyReleased(Keyboard::Key key);
		
	private:
		//Member variables GO HERE 
		std::vector<Block*> m_Blocks;
		AssetLoading m_Loader;

		Sprite* m_Background;

		Sprite* m_LevelLeft[BANNER_NUMS]; //It equals 6
		Sprite* m_LevelRight[BANNER_NUMS]; //

		void CreateBlock();
		void Reset(bool playSound);

		int m_Level;
	};
}
