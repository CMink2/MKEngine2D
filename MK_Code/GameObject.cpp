#include "GameObject.h"
namespace MK
{
	GameObject::GameObject()
	{
		//생성자 코드 작성
	}

	GameObject::~GameObject()
	{
		//소멸자 코드 작성
	}

	void GameObject::Init()
	{
		//Transform, SpriteRenderer 초기화.
		GetTransform().Init(); // Transform 초기화
		GetSpriteRenderer().SetGameObject(this); // SpriteRenderer에 GameObject 설정
	}

	void GameObject::Update()
	{

	}

	void GameObject::LateUpdate()
	{
		// 후처리 업데이트 코드 작성
	}

	void GameObject::Render(HDC hdc)
	{
		m_spriteRenderer.Render(hdc);
	}

}