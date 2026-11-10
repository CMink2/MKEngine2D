#pragma once
#include "MKInput.h"
#include "CommonInclude.h"

namespace MK
{
	class GameObject
	{
	public:
		GameObject();
		~GameObject();
		void Init();
		void Update();
		void LateUpdate();
		void Render(HDC hdc);

	private:
		//게임 오브젝트의 위치
		float m_x = 0.0f;
		float m_y = 0.0f;
	};
}


