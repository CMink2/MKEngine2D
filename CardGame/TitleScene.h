#pragma once
#include "MKEngine/Scene.h"

namespace MK
{
	//게임 시작 화면. 배경을 보여주고, 키를 누르면 PlayScene으로 넘어간다.
	class TitleScene : public Scene
	{
	public:
		TitleScene();
		~TitleScene();

		void Update() override;

		void OnEnter() override;
		void OnExit() override;

	private:
		GameObject* m_backGround;
	};
}
