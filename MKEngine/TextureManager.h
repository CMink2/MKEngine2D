#pragma once
#include "CommonInclude.h"
#include "Texture.h"
#include <map>

namespace MK
{
	class Renderer;

	//이미지 파일을 텍스처로 불러온다. 같은 경로를 쓰는 동안에는 한 장만 올려 함께 쓴다.
	class TextureManager
	{
	public:
		static void Init(Renderer* renderer);
		static void Release();

		//실패하면 nullptr.
		static std::shared_ptr<Texture> Load(const std::wstring& path);
	private:
		static Renderer* m_renderer;	//Application이 소유한다.
		static std::map<std::wstring, std::weak_ptr<Texture>> m_textures;
	};
}
