#include "Application.h"
namespace MK
{
	Application::Application()
	{
		//생성자 코드 작성
	}
	Application::~Application()
	{
		//소멸자 코드 작성
	}

	void Application::Init(HWND hwnd)
	{
		// 초기화 코드 작성
		m_hwnd = hwnd;
		m_hdc = GetDC(hwnd);
	}
	void Application::Run()
	{
		//동작 코드 작성.
		Update();
		LateUpdate();
		Render();
	}
	void Application::Update()
	{
		m_player.Update();
	}
	void Application::LateUpdate()
	{
		// 후처리 업데이트 코드 작성
	}
	void Application::Render()
	{
		m_player.Render(m_hdc);
	}
}
