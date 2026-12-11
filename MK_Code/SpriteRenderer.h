#pragma once
#include "CommonInclude.h"
#include "GameObject.h"

namespace MK
{
	class SpriteRenderer
	{
	public:
		SpriteRenderer();
		SpriteRenderer(GameObject* gameObject);
		~SpriteRenderer();
		void SpriteRender(HDC hdc);

		HDC& GetHdc() { return m_hdc; }
		HPEN& GetHPen() { return m_hPen; }
		HPEN& GetOldPen() { return m_oldPen; }
		HBRUSH& GetHBrush() { return m_hBrush; }
		HBRUSH& GetOldBrush() { return m_oldBrush; }


		void SetGameObject(GameObject* gameObject) { m_gameObject = gameObject; }
		void SetHdc(HDC hdc) { m_hdc = hdc; }
		void SetHPen(HPEN hPen) { m_hPen = hPen; }
		void SetOldPen(HPEN oldPen) { m_oldPen = oldPen; }
		void SetHBrush(HBRUSH hBrush) { m_hBrush = hBrush; }
		void SetOldBrush(HBRUSH oldBrush) { m_oldBrush = oldBrush; }
		
		GameObject& GetGameObject() { return *m_gameObject; }
	private:
		GameObject* m_gameObject;
		HDC m_hdc;
		HBRUSH m_hBrush;
		HBRUSH m_oldBrush;
		HPEN m_hPen;
		HPEN m_oldPen;
	};
}


