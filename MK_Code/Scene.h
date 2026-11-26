#pragma once
#include "CommonInclude.h"
#include "GameObject.h"
#include "Entity.h"

namespace MK 
{
	class Scene : public Entity
	{
	public:
		Scene();
		~Scene();
		void Init();
		void Update();
		void LateUpdate();
		void Render(HDC hdc);
	private:
		std::vector<GameObject*> m_gameObjects;
	};
}

