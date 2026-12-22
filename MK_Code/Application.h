#pragma once
#include "CommonInclude.h"
#include "GameObject.h"

namespace MK
{
	class Application
	{
	public:
		Application();
		~Application();

		void Init(HWND hwnd, int width, int height);
		void Run();				//게임 루프 동안 동작할 함수.
		void Release();			//게임 루프가 끝난 뒤 정리할 함수. GdiplusShutdown 전에 호출.

		void Update();			//프레임마다 동작할 함수.
		void LateUpdate();		//프레임마다 동작할 함수. Update 이후에 동작.
		void Render();			//프레임마다 동작할 함수. LateUpdate 이후에 동작. (그리기 전용)
	private :
		HWND m_hwnd;			//윈도우 핸들.
		HDC m_hdc;				//윈도우 DC 핸들.

        HBITMAP m_backBufferBitmap;
        HDC m_backBufferDC;
        int m_windowWidth;
        int m_windowHeight;

		//BackBufferDC가 들고 있던 원래 종이.
		HBITMAP oldBitMap;

		void ClearBackBuffer();
		void CopyRenderTarget();
	};
}


