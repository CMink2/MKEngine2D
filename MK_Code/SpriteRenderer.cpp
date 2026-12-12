#include "SpriteRenderer.h"
//실제 게임 오브젝트 관련 함수를 사용해야 하니 전방선언만으로 부족해서 include 한다.
#include "GameObject.h"


MK::SpriteRenderer::SpriteRenderer()
{
	m_gameObject = nullptr;
	m_hBrush = nullptr;
	m_oldBrush = nullptr;
	m_hPen = nullptr;
	m_oldPen = nullptr;
}
MK::SpriteRenderer::SpriteRenderer(GameObject* gameObject)
{
	m_gameObject = gameObject;
	m_hBrush = nullptr;
	m_oldBrush = nullptr;
	m_hPen = nullptr;
	m_oldPen = nullptr;
}

MK::SpriteRenderer::~SpriteRenderer()
{
}

void MK::SpriteRenderer::SpriteRender(HDC hdc)
{
	m_hBrush = CreateSolidBrush(RGB(255, 0, 0)); //빨간색 브러시 생성 (배경 색)
	m_oldBrush = (HBRUSH)SelectObject(hdc, m_hBrush); //브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)

	m_hPen = CreatePen(PS_SOLID, 5, RGB(0, 255, 0)); //초록색 펜 생성 (선 색)
	m_oldPen = (HPEN)SelectObject(hdc, m_hPen); //펜 선택 (이거 반환값이 있다. 이전 펜을 반환한다.)
	
	//사각형 그리기
	Rectangle(hdc, 100 + GetGameObject().GetTransform().GetPosition().GetX(), 100 + GetGameObject().GetTransform().GetPosition().GetY(),
		200 + GetGameObject().GetTransform().GetPosition().GetX(), 200 + GetGameObject().GetTransform().GetPosition().GetY());

	SelectObject(hdc, m_oldBrush); //이전 브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)
	SelectObject(hdc, m_oldPen); //이전 브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)
	DeleteObject(m_hBrush);		//사용한 브러시 삭제
	DeleteObject(m_hPen);			//사용한 펜 삭제
}


