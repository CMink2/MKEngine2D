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
		m_x = 0.0f;
		m_y = 0.0f;
	}

	void GameObject::Update()
	{
		// 업데이트 코드 작성
		if (MKInput::GetKey(KeyCode::Left))
		{
			m_x -= m_speed * MK::MKTime::GetDeltaTime();
		}
		if (MKInput::GetKey(KeyCode::Right))
		{
			m_x += m_speed * MK::MKTime::GetDeltaTime();
		}
		if (MKInput::GetKey(KeyCode::Up))
		{
			m_y -= m_speed * MK::MKTime::GetDeltaTime();
		}
		if (MKInput::GetKey(KeyCode::Down))
		{
			m_y += m_speed * MK::MKTime::GetDeltaTime();
		}
	}

	void GameObject::LateUpdate()
	{
		// 후처리 업데이트 코드 작성
	}

	void GameObject::Render(HDC hdc)
	{
		//그리기 코드 작성
		//동적 할당으로 생성된 Brush다 그래서 반드시 사용 후에 지워줘야 한다.
		HBRUSH hBrush = CreateSolidBrush(RGB(255, 0, 0)); //빨간색 브러시 생성 (배경 색)
		HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, hBrush); //브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)
		HPEN hPen = CreatePen(PS_SOLID, 5, RGB(0, 255, 0)); //초록색 펜 생성 (선 색)
		HPEN oldPen = (HPEN)SelectObject(hdc, hPen); //펜 선택 (이거 반환값이 있다. 이전 펜을 반환한다.)

		Rectangle(hdc, 100 + m_x, 100 + m_y, 200 + m_x, 200 + m_y); //사각형 그리기

		SelectObject(hdc, oldBrush); //이전 브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)
		SelectObject(hdc, oldPen); //이전 브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)
		DeleteObject(hBrush);		//사용한 브러시 삭제
		DeleteObject(hPen);			//사용한 펜 삭제
	}

}