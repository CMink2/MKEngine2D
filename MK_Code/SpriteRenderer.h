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

		void ImageLoad(const std::wstring& path);
	private:
		Gdiplus::Image* m_Image;
		HBRUSH m_hBrush;
		HBRUSH m_oldBrush;
		HPEN m_hPen;
		HPEN m_oldPen;
	};
}


