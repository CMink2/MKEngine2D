#include "Player.h"

void MK::Player::Init()
{
	GetTransform().Init(); // Transform 초기화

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
	//그리기 코드 작성
		//동적 할당으로 생성된 Brush다 그래서 반드시 사용 후에 지워줘야 한다.
	HBRUSH hBrush = CreateSolidBrush(RGB(255, 0, 0)); //빨간색 브러시 생성 (배경 색)
	HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, hBrush); //브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)
	HPEN hPen = CreatePen(PS_SOLID, 5, RGB(0, 255, 0)); //초록색 펜 생성 (선 색)
	HPEN oldPen = (HPEN)SelectObject(hdc, hPen); //펜 선택 (이거 반환값이 있다. 이전 펜을 반환한다.)

	Rectangle(hdc, 100 + GetTransform().GetPosition().GetX(), 100 + GetTransform().GetPosition().GetY(), 200 + GetTransform().GetPosition().GetX(), 200 + GetTransform().GetPosition().GetY()); //사각형 그리기

	SelectObject(hdc, oldBrush); //이전 브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)
	SelectObject(hdc, oldPen); //이전 브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)
	DeleteObject(hBrush);		//사용한 브러시 삭제
	DeleteObject(hPen);			//사용한 펜 삭제
}
