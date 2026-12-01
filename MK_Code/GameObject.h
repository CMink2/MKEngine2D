#pragma once
#include "MKInput.h"
#include "MKTime.h"
#include "CommonInclude.h"
#include "Entity.h"

namespace MK
{
	class GameObject :public Entity
	{
	public:
		GameObject();
		~GameObject();
		virtual void Init() override;
		virtual void Update() override;
		virtual void LateUpdate() override;
		virtual void Render(HDC hdc) override;
		
		//게임 오브젝트의 위치
		float m_x = 0.0f;
		float m_y = 0.0f;
	private:

		float m_speed = 0.0f; //게임 오브젝트의 속도
	};
}
