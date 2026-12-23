#pragma once
#include "CommonInclude.h"
#include "Component.h"
#include "DrawTypes.h"

namespace MK
{
	class Texture;

	//GameObject의 위치에 이미지를 그린다. 이미지가 없으면 색을 칠한 사각형을 그린다.
	class SpriteRenderer : public Component
	{
	public:
		SpriteRenderer();
		~SpriteRenderer();
		void Render(Renderer& renderer) override;

		//이미지를 불러온다. 실패하면 false를 반환하고 기존 이미지는 그대로 둔다.
		bool ImageLoad(const std::wstring& path);

		//이미지에 곱할 색. 이미지가 없으면 사각형 색. a로 투명도를 정한다.
		void SetColor(const Color& color) { m_color = color; }
		//위치와 회전의 기준점. (0, 0)은 왼쪽 위, (0.5, 0.5)는 가운데(기본값).
		void SetPivot(float x, float y) { m_pivot.Set(x, y); }
	private:
		std::shared_ptr<Texture> m_texture;	//같은 이미지를 쓰는 오브젝트끼리 함께 쓴다.
		Color m_color;
		Vector m_pivot;
	};
}
