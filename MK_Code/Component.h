#pragma once
#include "CommonInclude.h"
#include "Entity.h"

namespace MK 
{
	//전방 선언임.
	class GameObject;

	class Component : public Entity
	{
	public:
		Component();

		void SetGameObject(GameObject* gameObject) { m_gameObject = gameObject; }
		GameObject& GetGameObject() { return *m_gameObject; }
	private:
		GameObject* m_gameObject;
	};
}


