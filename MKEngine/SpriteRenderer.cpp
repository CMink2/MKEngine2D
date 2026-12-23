#include "SpriteRenderer.h"
//실제 게임 오브젝트 관련 함수를 사용해야 하니 전방선언만으로 부족해서 include 한다.
#include "GameObject.h"


MK::SpriteRenderer::SpriteRenderer()
{
	SetGameObject(nullptr);
	m_hBrush = nullptr;
	m_oldBrush = nullptr;
	m_hPen = nullptr;
	m_oldPen = nullptr;
}
MK::SpriteRenderer::SpriteRenderer(GameObject* gameObject)
{
	SetGameObject(gameObject);
	m_hBrush = nullptr;
	m_oldBrush = nullptr;
	m_hPen = nullptr;
	m_oldPen = nullptr;
}

MK::SpriteRenderer::~SpriteRenderer()
{
}

void MK::SpriteRenderer::Render(HDC hdc)
{
	Transform* tr = GetGameObject().GetComponent<Transform>();
	Vector pos = tr->GetPosition();

	//이미지가 있는지 확인한다.
	if (m_Image != nullptr)
	{
		Gdiplus::Graphics graphcis(hdc);
		graphcis.DrawImage(m_Image.get(), Gdiplus::Rect(pos.GetX(), pos.GetY(), m_Image->GetWidth(), m_Image->GetHeight()));
	}
	else
	{
		m_hBrush = CreateSolidBrush(RGB(255, 0, 0)); //빨간색 브러시 생성 (배경 색)
		m_oldBrush = (HBRUSH)SelectObject(hdc, m_hBrush); //브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)

		m_hPen = CreatePen(PS_SOLID, 5, RGB(0, 255, 0)); //초록색 펜 생성 (선 색)
		m_oldPen = (HPEN)SelectObject(hdc, m_hPen); //펜 선택 (이거 반환값이 있다. 이전 펜을 반환한다.)
		
		//GameObject 그리기.
		Rectangle(hdc, pos.GetX() - GetGameObject().GetWidth() / (float)2.f, pos.GetY() - GetGameObject().GetHeight() / (float)2.f,
			pos.GetX() + GetGameObject().GetWidth() / (float)2.f, pos.GetY() + GetGameObject().GetHeight() / (float)2.f);

		SelectObject(hdc, m_oldBrush); //이전 브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)
		SelectObject(hdc, m_oldPen); //이전 브러시 선택 (이거 반환값이 있다. 이전 브러시를 반환한다.)
		DeleteObject(m_hBrush);		//사용한 브러시 삭제
		DeleteObject(m_hPen);			//사용한 펜 삭제
	}
}

bool MK::SpriteRenderer::ImageLoad(const std::wstring& path)
{
	std::unique_ptr<Gdiplus::Image> image(Gdiplus::Image::FromFile(path.c_str()));

	//FromFile은 실패해도 nullptr이 아닐 수 있어서 상태까지 확인해야 한다.
	if (image == nullptr || image->GetLastStatus() != Gdiplus::Ok)
	{
		MessageBox(nullptr, (L"이미지를 불러오지 못했습니다.\n" + path).c_str(), L"이미지 로드 오류", MB_OK);
		return false;
	}

	m_Image = std::move(image);
	return true;
}


