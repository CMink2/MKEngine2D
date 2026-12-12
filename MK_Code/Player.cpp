#include "Player.h"

void MK::Player::Init()
{
	GetTransform().Init(); // Transform 초기화
	GetSpriteRenderer().SetGameObject(this); // SpriteRenderer에 GameObject 설정

	SetSpeed(200.0f); // 플레이어 속도 설정
}

void MK::Player::Update()
{
	// 업데이트 코드 작성
	if (MKInput::GetKey(KeyCode::Left))
	{
		GetTransform().SetPosition(GetTransform().GetPosition().GetX() - m_speed * MK::MKTime::GetDeltaTime(), GetTransform().GetPosition().GetY());
	}
	if (MKInput::GetKey(KeyCode::Right))
	{
		GetTransform().SetPosition(GetTransform().GetPosition().GetX() + m_speed * MK::MKTime::GetDeltaTime(), GetTransform().GetPosition().GetY());
	}
	if (MKInput::GetKey(KeyCode::Up))
	{
		GetTransform().SetPosition(GetTransform().GetPosition().GetX(), GetTransform().GetPosition().GetY() - m_speed * MK::MKTime::GetDeltaTime());
	}
	if (MKInput::GetKey(KeyCode::Down))
	{
		GetTransform().SetPosition(GetTransform().GetPosition().GetX(), GetTransform().GetPosition().GetY() + m_speed * MK::MKTime::GetDeltaTime());
	}
}

void MK::Player::LateUpdate()
{

}

void MK::Player::Render(HDC hdc)
{
	GetSpriteRenderer().SpriteRender(hdc); // 플레이어 렌더링
}
