#pragma once
#include "CommonInclude.h"

namespace MK
{
	class Renderer;

	class MKTime
	{
	public:
		static float GetDeltaTime(); //deltaTime을 반환하는 정적 함수
		static void Init(); //deltaTime을 초기화하는 정적 함수
		static void Update(); //deltaTime을 업데이트하는 정적 함수
		static void Render(Renderer& renderer); //deltaTime을 출력하는 정적 함수

	private:
		static float m_deltaTime; //deltaTime을 저장하는 정적 변수
		static long long m_frequency; //쿼리 성능 카운터의 주파수를 저장하는 정적 변수
		static long long m_lastTime; //이전 프레임의 시간을 저장하는 정적 변수
		static long long m_currentTime; //현재 프레임의 시간을 저장하는 정적 변수
	};
}

