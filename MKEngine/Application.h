#pragma once
#include "CommonInclude.h"

namespace MK
{
	class Renderer;

	class Application
	{
	public:
		Application();
		~Application();

		//엔진만 초기화한다. Scene 등록과 SceneManager::Start는 이 다음에 게임이 한다.
		//windowHandle은 HWND, width와 height는 게임 해상도이자 처음 창 크기.
		bool Init(void* windowHandle, int width, int height);
		void Run();				//게임 루프 동안 동작할 함수.
		void Release();			//게임 루프가 끝난 뒤 정리할 함수. Scene, 텍스처, 렌더러 순으로 해제한다.

		void Update();			//프레임마다 동작할 함수.
		void LateUpdate();		//프레임마다 동작할 함수. Update 이후에 동작.
		void Render();			//프레임마다 동작할 함수. LateUpdate 이후에 동작. (그리기 전용)
	private :
		void* m_windowHandle;	//윈도우 핸들(HWND).
		int m_windowWidth;		//지금 창 안쪽 크기.
		int m_windowHeight;
		std::unique_ptr<Renderer> m_renderer;

		//창 크기가 바뀌었으면 렌더러에 알린다. 그릴 수 없는 상태면 false.
		bool UpdateWindowSize();
		//그래픽 장치를 더 쓸 수 없을 때 알리고 게임을 끝낸다.
		void QuitByRenderError();
	};
}
