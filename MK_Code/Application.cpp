#include "Application.h"
#include "MKInput.h"
#include "MKTime.h"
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

		MKTime::Init(); //deltaTime 초기화
		MKInput::Init(); //키보드 입력 초기화

		m_player.SetSpeed(200.0f); //게임 오브젝트 속도 설정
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

		MKTime::Update(); //deltaTime 업데이트
	}
	void Application::LateUpdate()
	{
		// 후처리 업데이트 코드 작성
	}
	void Application::Render()
	{	
		MKTime::Render(m_hdc); //deltaTime 업데이트
		m_player.Render(m_hdc);
	}
}
