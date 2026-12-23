#pragma once
#include "Vector.h"
#include "Component.h"
namespace MK 
{
	class Transform : public Component
	{
	public:
			Transform();
			~Transform();

			void SetPosition(float x, float y);
			Vector GetPosition() const { return m_position; }
	private:
		//기본값은 (0, 0). Init에서 다시 초기화하면 Scene 생성자에서 정한 위치가 사라진다.
		Vector m_position;
	};
}


