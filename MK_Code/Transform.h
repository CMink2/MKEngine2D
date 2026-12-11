#pragma once
#include "Vector.h"
namespace MK 
{
	class Transform
	{
	public:
			Transform();
			~Transform();

			void SetPosition(float x, float y);
			Vector GetPosition() const { return m_position; }

			void Init();
	private:
		Vector m_position;
	};
}


