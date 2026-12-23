#pragma once
#include "MKEngine/GameObject.h"

namespace MK
{
	class Player : public GameObject
	{
	public:
		void Init() override;
		void Update() override;

		void SetSpeed(float speed) { m_speed = speed; }
		float GetSpeed() { return m_speed; }

	private:
		void Move();
		float m_speed;
	};
}



