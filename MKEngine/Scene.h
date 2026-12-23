#pragma once
#include "CommonInclude.h"
#include "GameObject.h"
#include "Entity.h"
#include "Layer.h"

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
		virtual void Render(Renderer& renderer);

		virtual void OnEnter();
		virtual void OnExit();

		void AddGameObject(GameObject* obj, LayerType layerType);
	private:
		//std::vector<GameObject*> m_gameObjects;
		std::vector<Layer*> m_layers;
	};
}

