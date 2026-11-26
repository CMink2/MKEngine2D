#pragma once
#include "MKInput.h"
#include "MKTime.h"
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
		void SetSpeed(float speed) { m_speed = speed; }
		float GetSpeed() { return m_speed; }

	private:
		//게임 오브젝트의 위치
		float m_x = 0.0f;
		float m_y = 0.0f;

		float m_speed = 0.0f; //게임 오브젝트의 속도
	};
}


