#include "Player.h"

void MK::Player::Init()
{
	GameObject::Init();
	//플레이어 크기 설정
	SetWidth(100);
	SetHeight(100);
	//이미지가 생기기 전까지 빨간 사각형으로 보인다.
	GetComponent<SpriteRenderer>()->SetColor({ 1.0f, 0.0f, 0.0f, 1.0f });

	SetSpeed(200.0f); // 플레이어 속도 설정

	SetName(L"Player");
}

void MK::Player::Update()
{	
	//GameObject Update 이후 작업.
	GameObject::Update();
	Move();
}

void MK::Player::Move()
{
	// 업데이트 코드 작성
	if (MKInput::GetKey(KeyCode::Left))
	{
		GetComponent<Transform>()->SetPosition(GetComponent<Transform>()->GetPosition().GetX() - m_speed * MK::MKTime::GetDeltaTime(), GetComponent<Transform>()->GetPosition().GetY());
	}
	if (MKInput::GetKey(KeyCode::Right))
	{
		GetComponent<Transform>()->SetPosition(GetComponent<Transform>()->GetPosition().GetX() + m_speed * MK::MKTime::GetDeltaTime(), GetComponent<Transform>()->GetPosition().GetY());
	}
	if (MKInput::GetKey(KeyCode::Up))
	{
		GetComponent<Transform>()->SetPosition(GetComponent<Transform>()->GetPosition().GetX(), GetComponent<Transform>()->GetPosition().GetY() - m_speed * MK::MKTime::GetDeltaTime());
	}
	if (MKInput::GetKey(KeyCode::Down))
	{
		GetComponent<Transform>()->SetPosition(GetComponent<Transform>()->GetPosition().GetX(), GetComponent<Transform>()->GetPosition().GetY() + m_speed * MK::MKTime::GetDeltaTime());
	}
}


