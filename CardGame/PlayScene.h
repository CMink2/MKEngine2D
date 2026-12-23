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
		//렌더러 확인용 예시 손패. 전투를 만들 때 실제 덱으로 바꾼다.
		void AddSampleHand();

		Player* m_player;
		GameObject* m_backGroundImage;
	};
}


