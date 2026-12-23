#pragma once
#include "CommonInclude.h"
#include "Entity.h"
#include "GameObject.h"

namespace MK 
{
	// 선언 순서 = 업데이트, 그리기 순서 (위에 있을수록 먼저 그려져서 뒤에 깔린다)
	enum class LayerType
	{
		Background,
		Player,
		Monster,
		UI,
		End,	// 레이어 개수. 새 레이어는 이 위에 추가
	};

	class Layer : public Entity
	{
	public :
		Layer();
		~Layer();
		void Init() override;
		void Update() override;
		void LateUpdate() override;
		void Render(Renderer& renderer) override;

		void AddGameObject(GameObject* obj);

	private:
		std::vector<GameObject*> m_gameObjects;
	};
}


