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
		virtual void Init();
		virtual void Update();
		virtual void LateUpdate();
		virtual void Render(HDC hdc);

		void AddGameObject(GameObject*obj);

		// 게임 오브젝트를 인덱스로 가져오는 함수
		const std::vector<GameObject*>& GetGameObject() { return m_gameObjects; }
		// 게임 오브젝트의 개수를 반환하는 함수
		int GetGameObjectCount() { return static_cast<int>(m_gameObjects.size()); }
	private:
		std::vector<GameObject*> m_gameObjects;
	};
}

