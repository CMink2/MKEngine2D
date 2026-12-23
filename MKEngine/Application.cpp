#include "Application.h"
#include "ErrorMessage.h"
#include "MKInput.h"
#include "MKTime.h"
#include "Renderer.h"
#include "SceneManager.h"
#include "TextureManager.h"
#include "WindowsInclude.h"
#include <objbase.h>

namespace MK
{
	Application::Application()
		:
		m_windowHandle(nullptr),
		m_windowWidth(0),
		m_windowHeight(0)
	{
	}

	Application::~Application() = default;

	bool Application::Init(void* windowHandle, int width, int height)
	{
		//이미지를 읽는 WIC가 COM을 쓴다.
		if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED)))
		{
			ShowError(L"COM을 초기화하지 못했습니다.", L"엔진 초기화 오류");
			return false;
		}

		m_windowHandle = windowHandle;
		HWND hwnd = static_cast<HWND>(windowHandle);

		RECT windowRect = { 0, 0, width, height };
		AdjustWindowRect(&windowRect, WS_OVERLAPPEDWINDOW, true);
		SetWindowPos(hwnd, nullptr, 0, 0, windowRect.right - windowRect.left, windowRect.bottom - windowRect.top, 0);
		ShowWindow(hwnd, SW_SHOWNORMAL);

		//화면이 작으면 요청한 크기보다 작게 만들어질 수 있어서 실제 크기를 읽는다.
		RECT clientRect = {};
		GetClientRect(hwnd, &clientRect);
		m_windowWidth = clientRect.right;
		m_windowHeight = clientRect.bottom;

		m_renderer = std::make_unique<Renderer>();
		if (!m_renderer->Init(windowHandle, width, height))
		{
			ShowError(L"Direct3D 11을 초기화하지 못했습니다.", L"엔진 초기화 오류");
			m_renderer.reset();
			CoUninitialize();
			return false;
		}
		TextureManager::Init(m_renderer.get());

		MKTime::Init(); //deltaTime 초기화
		MKInput::Init(); //키보드 입력 초기화
		return true;
	}

	void Application::Run()
	{
		//동작 코드 작성.
		Update();
		LateUpdate();
		Render();
	}

	void Application::Release()
	{
		//Scene이 들고 있는 텍스처가 모두 해제된 뒤에 렌더러를 해제한다.
		SceneManager::Release();
		TextureManager::Release();
		m_renderer.reset();
		CoUninitialize();
	}

	void Application::Update()
	{
		//키보드 입력 업데이트
		MKInput::Update();
		//SceneManager 업데이트.
		SceneManager::Update();

		MKTime::Update(); //deltaTime 업데이트
	}

	void Application::LateUpdate()
	{
		SceneManager::LateUpdate();
	}

	void Application::Render()
	{
		if (!UpdateWindowSize())
		{
			return;
		}

		m_renderer->BeginFrame();
		SceneManager::Render(*m_renderer);
		MKTime::Render(*m_renderer); //deltaTime 출력
		if (!m_renderer->EndFrame())
		{
			QuitByRenderError();
		}
	}

	bool Application::UpdateWindowSize()
	{
		RECT clientRect = {};
		GetClientRect(static_cast<HWND>(m_windowHandle), &clientRect);
		if (clientRect.right == 0 || clientRect.bottom == 0)
		{
			//최소화된 상태. 그릴 곳이 없으니 CPU를 다 쓰지 않게 쉰다.
			Sleep(10);
			return false;
		}
		if (clientRect.right == m_windowWidth && clientRect.bottom == m_windowHeight)
		{
			return true;
		}

		m_windowWidth = clientRect.right;
		m_windowHeight = clientRect.bottom;
		if (!m_renderer->Resize(m_windowWidth, m_windowHeight))
		{
			QuitByRenderError();
			return false;
		}
		return true;
	}

	void Application::QuitByRenderError()
	{
		//먼저 종료를 예약하면 오류 창이 바로 닫혀 버린다.
		ShowError(L"그래픽 장치를 더 이상 쓸 수 없어 게임을 끝냅니다.", L"그리기 오류");
		PostQuitMessage(1);
	}
}
