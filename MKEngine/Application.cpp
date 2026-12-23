#include "Application.h"
#include "MKInput.h"
#include "MKTime.h"
#include "SceneManager.h"
namespace MK
{
	Application::Application()
		:
		m_hwnd(nullptr),
		m_hdc(nullptr),
		m_backBufferBitmap(nullptr),
		m_backBufferDC(nullptr),
		m_windowWidth(0),
		m_windowHeight(0),
		oldBitMap(nullptr),
		m_gdiplusToken(0)
	{
		//생성자 코드 작성
	}
	Application::~Application()
	{
		//소멸자 코드 작성
		//백버퍼 원래 종이로 돌리기.
		DeleteObject(SelectObject(m_backBufferDC, oldBitMap));
		//만든 DC 제거.
		DeleteDC(m_backBufferDC);

		//빌린 DC 돌려주기
		ReleaseDC(m_hwnd, m_hdc);
	}

	void Application::Init(HWND hwnd, int width, int height)
	{
		// 초기화 코드 작성
		//Scene이 이미지를 불러오기 전에 GDI+가 시작되어 있어야 한다.
		Gdiplus::GdiplusStartupInput gdiplusInput;
		Gdiplus::GdiplusStartup(&m_gdiplusToken, &gdiplusInput, nullptr);

		m_hwnd = hwnd;
		m_hdc = GetDC(hwnd);

		RECT clientRect = { 0, 0, width, height };

		m_windowWidth = width;
		m_windowHeight = height;

		AdjustWindowRect(&clientRect, WS_OVERLAPPEDWINDOW, true);
		
		SetWindowPos(m_hwnd, nullptr, 0, 0, clientRect.right-clientRect.left, clientRect.bottom - clientRect.top, 0);
		ShowWindow(m_hwnd, true);

		//백버퍼 만들기
		m_backBufferBitmap = CreateCompatibleBitmap(m_hdc, m_windowWidth, m_windowHeight);
		m_backBufferDC = CreateCompatibleDC(m_hdc);

		//들고 있던 종이를 큰 종이로 바꿔든다.
		oldBitMap = (HBITMAP)SelectObject(m_backBufferDC, m_backBufferBitmap);

		MKTime::Init(); //deltaTime 초기화
		MKInput::Init(); //키보드 입력 초기화
	}

	void Application::ClearBackBuffer()
	{
		//배경 색으로 초기화
		Rectangle(m_backBufferDC, 0, 0, m_windowWidth, m_windowHeight);
	}

	void Application::CopyRenderTarget()
	{
		//실제 화면으로 교체
		BitBlt(m_hdc, 0, 0, m_windowWidth, m_windowHeight, m_backBufferDC, 0, 0, SRCCOPY);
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
		//SceneManager 해제.
		SceneManager::Release();

		//GDI+ 이미지를 들고 있는 Scene들이 모두 해제된 뒤에 종료한다.
		Gdiplus::GdiplusShutdown(m_gdiplusToken);
		m_gdiplusToken = 0;
	}
	void Application::Update()
	{
		// 업데이트 코드 작성
		//키보드 입력 업데이트
		MKInput::Update();
		//SceneManager 업데이트.
		SceneManager::Update();

		MKTime::Update(); //deltaTime 업데이트
	}
	void Application::LateUpdate()
	{
		// 후처리 업데이트 코드 작성
		//SceneManager 업데이트.
		SceneManager::LateUpdate();
	}
	void Application::Render()
	{	
		//BackBuffer에 그려주기.
		ClearBackBuffer();
		//SceneManager 업데이트.
		SceneManager::Render(m_backBufferDC);
		//deltaTime 업데이트
		MKTime::Render(m_backBufferDC); //deltaTime 업데이트

		CopyRenderTarget();
	}
}
