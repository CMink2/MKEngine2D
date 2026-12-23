//엔진 내부 전용.
#pragma once
#include <string>
#include <vector>

namespace MK
{
	struct DecodedImage
	{
		std::vector<unsigned char> pixels;	//BGRA, 알파가 미리 곱해진 값.
		unsigned int width = 0;
		unsigned int height = 0;
	};

	//png, jpg 등을 읽는다. COM이 초기화되어 있어야 한다.
	bool DecodeImage(const std::wstring& path, DecodedImage& result);
}
