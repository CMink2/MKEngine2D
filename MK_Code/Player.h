#pragma once
#include "GameObject.h"

namespace MK
{
	class Player : public GameObject
	{
	public:
		void Init() override;
		void Update() override;
		void LateUpdate() override;
		void Render(HDC hdc) override;

		void SetSpeed(float speed) { m_speed = speed; }
		float GetSpeed() { return m_speed; }

	private:
		float m_speed;
	};
}



