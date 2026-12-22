#pragma once
#include "CommonInclude.h"
#include "Component.h"
//순환 참조로 인해 전방 선언한 케이스입니다.

namespace MK
{
	class GameObject;

	class SpriteRenderer : public Component
	{
	public:
		SpriteRenderer();
		SpriteRenderer(GameObject* gameObject);
		~SpriteRenderer();
		void Render(HDC hdc) override;

		HPEN& GetHPen() { return m_hPen; }
		HPEN& GetOldPen() { return m_oldPen; }
		HBRUSH& GetHBrush() { return m_hBrush; }
		HBRUSH& GetOldBrush() { return m_oldBrush; }

		void SetHPen(HPEN hPen) { m_hPen = hPen; }
		void SetOldPen(HPEN oldPen) { m_oldPen = oldPen; }
		void SetHBrush(HBRUSH hBrush) { m_hBrush = hBrush; }
		void SetOldBrush(HBRUSH oldBrush) { m_oldBrush = oldBrush; }

		//이미지를 불러온다. 실패하면 false를 반환하고 기존 이미지는 그대로 둔다.
		bool ImageLoad(const std::wstring& path);
	private:
		//이미지는 SpriteRenderer가 소유한다. (소멸될 때 같이 해제)
		std::unique_ptr<Gdiplus::Image> m_Image;
		HBRUSH m_hBrush;
		HBRUSH m_oldBrush;
		HPEN m_hPen;
		HPEN m_oldPen;
	};
}


