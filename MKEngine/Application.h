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

		//엔진만 초기화한다. Scene 등록과 SceneManager::Start는 이 다음에 게임이 한다.
		void Init(HWND hwnd, int width, int height);
		void Run();				//게임 루프 동안 동작할 함수.
		void Release();			//게임 루프가 끝난 뒤 정리할 함수. Scene 해제 후 GDI+까지 종료한다.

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

		ULONG_PTR m_gdiplusToken;	//GDI+ 시작과 종료에 쓰는 토큰.

		void ClearBackBuffer();
		void CopyRenderTarget();
	};
}


