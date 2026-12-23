#pragma once
#include "MKEngine/Scene.h"
#include "Player.h"
namespace MK 
{
	class PlayScene : public Scene
	{
	public:
		PlayScene();
		~PlayScene();

	private:
		Player* m_player;
		GameObject* m_backGroundImage;
	};
}


