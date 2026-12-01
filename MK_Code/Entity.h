#pragma once
#include "CommonInclude.h"

namespace MK 
{
	class Entity
	{
	public:
		Entity();
		virtual ~Entity();
		virtual void Init();
		virtual void Update();
		virtual void LateUpdate();
		virtual void Render(HDC hdc);

		void SetName(const std::wstring& name);
	private:
		std::wstring m_name;
	};
}

