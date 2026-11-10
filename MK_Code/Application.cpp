#include "Application.h"
#include "MKInput.h"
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

		MKInput::Init(); //키보드 입력 초기화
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
		// 업데이트 코드 작성
		//키보드 입력 업데이트
		MKInput::Update();
		//게임 오브젝트 업데이트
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
