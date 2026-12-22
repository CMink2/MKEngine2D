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

			void Init() override;
	private:
		Vector m_position;
	};
}


