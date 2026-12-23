#pragma once
#include "CommonInclude.h"
#include "DrawTypes.h"

namespace MK
{
	class Texture;

	//Direct3D 11 렌더러. 그림은 모아서 한 번에 그리고, 글자는 DirectWrite로 그린다.
	//부른 순서대로 위에 쌓인다. 좌표는 창 크기와 상관없이 항상 게임 해상도 기준이다.
	class Renderer
	{
	public:
		Renderer();
		~Renderer();

		//windowHandle은 HWND. gameWidth, gameHeight는 게임 해상도.
		bool Init(void* windowHandle, int gameWidth, int gameHeight);

		//창 크기가 바뀌었을 때. 화면 비율을 지키고 남는 곳은 검게 둔다.
		bool Resize(int windowWidth, int windowHeight);

		void BeginFrame();
		//화면에 내보낸다. 그래픽 장치를 더 쓸 수 없으면 false.
		bool EndFrame();

		//rect는 placement.position을 원점으로 하는 좌표다.
		void DrawSprite(const Texture& texture, const Rect& rect, const Placement& placement, const Color& tint = Color());
		void DrawRect(const Rect& rect, const Placement& placement, const Color& color);
		//rect 너비를 넘으면 줄을 바꾼다. (windows.h의 DrawText 매크로와 겹치지 않는 이름)
		void DrawString(const std::wstring& text, const Rect& rect, const Placement& placement, const TextStyle& style);

		//보통은 TextureManager::Load를 쓴다.
		std::shared_ptr<Texture> CreateTexture(const std::wstring& path);
	private:
		struct Impl;	//DirectX 타입은 Renderer.cpp에 숨긴다.
		std::unique_ptr<Impl> m_impl;
	};
}
