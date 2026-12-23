#include "MKTime.h"

namespace MK
{
	float MKTime::m_deltaTime = 0.0f;
	LARGE_INTEGER MKTime::m_lastTime = {}; //이전 프레임의 시간을 저장하는 정적 변수
	LARGE_INTEGER MKTime::m_currentTime = {}; //현재 프레임의 시간을 저장하는 정적 변수
	LARGE_INTEGER MKTime::m_frequency = {}; //쿼리 성능 카운터의 주파수를 저장하는 정적 변수

	void MKTime::Init()
	{
		QueryPerformanceFrequency(&m_frequency);
		QueryPerformanceCounter(&m_lastTime);
		m_deltaTime = 0.0f;
	}

	void MKTime::Update()
	{
		QueryPerformanceCounter(&m_currentTime);
		m_deltaTime = (float)(m_currentTime.QuadPart - m_lastTime.QuadPart) / (float)m_frequency.QuadPart;
		m_lastTime = m_currentTime;
	}

	void MKTime::Render(HDC hdc)
	{
		// deltaTime을 출력하는 코드 작성
		std::wstring deltaTimeStr = L"Delta Time: " + std::to_wstring(m_deltaTime);

		// 출력할 문자열의 길이를 계산하여 TextOut 함수에 전달
		TextOut(hdc, 0, 0, deltaTimeStr.c_str(), (int)deltaTimeStr.length());
	}

	float MKTime::GetDeltaTime()
	{
		return m_deltaTime;
	}
}