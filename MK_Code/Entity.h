#pragma once
#include "CommonInclude.h"

namespace MK 
{
	class Entity
	{
	public:
		Entity();
		virtual ~Entity();
		void Init();
		void Update();
		void LateUpdate();
		void Render(HDC hdc);
	private:
		std::wstring m_name;
	};
}

