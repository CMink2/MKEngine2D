#include "GameObject.h"
namespace MK
{
	GameObject::GameObject()
		:
		m_width(0.0f),
		m_height(0.0f)
	{
		//생성자 코드 작성
		//Transform, SpriteRenderer 초기화.
		AddComponent<SpriteRenderer>();
		AddComponent<Transform>();
	}

	GameObject::~GameObject()
	{
		//소멸자 코드 작성

		for (Component* comp : m_components)
		{
			delete comp;
		}
	}

	void GameObject::Init()
	{
		for (Component* comp : m_components)
		{
			comp->Init();
		}
	}

	void GameObject::Update()
	{
		for (Component* comp : m_components)
		{
			comp->Update();
		}
	}

	void GameObject::LateUpdate()
	{
		// 후처리 업데이트 코드 작성
		for (Component* comp : m_components)
		{
			comp->LateUpdate();
		}
	}

	void GameObject::Render(Renderer& renderer)
	{
		// 후처리 업데이트 코드 작성
		for (Component* comp : m_components)
		{
			comp->Render(renderer);
		}
	}

}

