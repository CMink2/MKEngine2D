#pragma once
#include "Vector.h"
#include <string>

namespace MK
{
	//색. 0.0 ~ 1.0. a가 0이면 완전히 투명하다.
	struct Color
	{
		float r = 1.0f;
		float g = 1.0f;
		float b = 1.0f;
		float a = 1.0f;
	};

	//왼쪽 위 좌표와 크기.
	struct Rect
	{
		float x = 0.0f;
		float y = 0.0f;
		float width = 0.0f;
		float height = 0.0f;
	};

	//그릴 위치. Rect를 position 기준으로 확대하고 회전한 뒤 옮긴다.
	//같은 Placement로 그림과 글자를 그리면 한 덩어리처럼 같이 움직인다.
	struct Placement
	{
		Vector position;
		float rotation = 0.0f;	//도(degree). 시계 방향.
		float scale = 1.0f;
	};

	enum class TextAlign
	{
		Start,	//왼쪽 또는 위
		Center,
		End,	//오른쪽 또는 아래
	};

	struct TextStyle
	{
		std::wstring font = L"맑은 고딕";
		float size = 20.0f;
		bool bold = false;
		Color color;
		TextAlign horizontal = TextAlign::Start;
		TextAlign vertical = TextAlign::Start;
	};
}
