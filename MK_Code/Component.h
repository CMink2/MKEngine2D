#pragma once
#include "CommonInclude.h"

namespace MK 
{
	//전방 선언임.
	class GameObject;

	class Component
	{
	public:
		Component();
		virtual ~Component();
		virtual void Init();
		virtual void Update();
		virtual void LateUpdate();
		virtual void Render(HDC hdc);

		void SetGameObject(GameObject* gameObject) { m_gameObject = gameObject; }
		GameObject& GetGameObject() { return *m_gameObject; }
	private:
		GameObject* m_gameObject;
	};
}


