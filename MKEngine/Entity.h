#pragma once
#include "CommonInclude.h"

namespace MK 
{
	class Renderer;

	class Entity
	{
	public:
		Entity();
		virtual ~Entity();
		virtual void Init();
		virtual void Update();
		virtual void LateUpdate();
		virtual void Render(Renderer& renderer);

		void SetName(const std::wstring& name);
	private:
		std::wstring m_name;
	};
}

