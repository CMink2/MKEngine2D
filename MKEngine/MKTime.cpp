#include "MKTime.h"
#include "Renderer.h"
#include "WindowsInclude.h"

namespace
{
	long long GetCounter()
	{
		LARGE_INTEGER counter = {};
		QueryPerformanceCounter(&counter);
		return counter.QuadPart;
	}
}

namespace MK
{
	float MKTime::m_deltaTime = 0.0f;
	long long MKTime::m_lastTime = 0; //이전 프레임의 시간을 저장하는 정적 변수
	long long MKTime::m_currentTime = 0; //현재 프레임의 시간을 저장하는 정적 변수
	long long MKTime::m_frequency = 0; //쿼리 성능 카운터의 주파수를 저장하는 정적 변수

	void MKTime::Init()
	{
		LARGE_INTEGER frequency = {};
		QueryPerformanceFrequency(&frequency);
		m_frequency = frequency.QuadPart;
		m_lastTime = GetCounter();
		m_deltaTime = 0.0f;
	}

	void MKTime::Update()
	{
		m_currentTime = GetCounter();
		m_deltaTime = (float)(m_currentTime - m_lastTime) / (float)m_frequency;
		m_lastTime = m_currentTime;
	}

	void MKTime::Render(Renderer& renderer)
	{
		// deltaTime을 출력하는 코드 작성
		std::wstring deltaTimeStr = L"Delta Time: " + std::to_wstring(m_deltaTime);

		TextStyle style;
		style.size = 14.0f;
		renderer.DrawString(deltaTimeStr, { 4.0f, 2.0f, 300.0f, 20.0f }, Placement(), style);
	}

	float MKTime::GetDeltaTime()
	{
		return m_deltaTime;
	}
}