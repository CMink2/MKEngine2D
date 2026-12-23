#pragma once
#include <memory>

namespace MK
{
	//GPU에 올라간 이미지. TextureManager::Load로 얻는다.
	class Texture
	{
	public:
		~Texture();
		Texture(const Texture&) = delete;
		Texture& operator=(const Texture&) = delete;

		int GetWidth() const { return m_width; }
		int GetHeight() const { return m_height; }
	private:
		friend class Renderer;
		struct Impl;	//DirectX 타입은 TextureImpl.h에 숨긴다.

		Texture(std::unique_ptr<Impl> impl, int width, int height);

		std::unique_ptr<Impl> m_impl;
		int m_width;
		int m_height;
	};
}
