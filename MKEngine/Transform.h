#pragma once
#include "Vector.h"
#include "Component.h"
#include "DrawTypes.h"
namespace MK 
{
	class Transform : public Component
	{
	public:
			Transform();
			~Transform();

			void SetPosition(float x, float y);
			Vector GetPosition() const { return m_position; }

			//도(degree). 시계 방향.
			void SetRotation(float rotation) { m_rotation = rotation; }
			float GetRotation() const { return m_rotation; }

			void SetScale(float scale) { m_scale = scale; }
			float GetScale() const { return m_scale; }

			//렌더러에 넘길 위치, 회전, 크기 묶음.
			Placement GetPlacement() const { return { m_position, m_rotation, m_scale }; }
	private:
		//기본값은 (0, 0). Init에서 다시 초기화하면 Scene 생성자에서 정한 위치가 사라진다.
		Vector m_position;
		float m_rotation = 0.0f;
		float m_scale = 1.0f;
	};
}


