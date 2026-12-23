#include "TextureManager.h"
#include "Renderer.h"

namespace MK
{
	Renderer* TextureManager::m_renderer = nullptr;
	std::map<std::wstring, std::weak_ptr<Texture>> TextureManager::m_textures = {};

	void TextureManager::Init(Renderer* renderer)
	{
		m_renderer = renderer;
	}

	void TextureManager::Release()
	{
		m_textures.clear();
		m_renderer = nullptr;
	}

	std::shared_ptr<Texture> TextureManager::Load(const std::wstring& path)
	{
		if (m_renderer == nullptr)
		{
			return nullptr;
		}

		auto iter = m_textures.find(path);
		if (iter != m_textures.end())
		{
			//아직 쓰는 곳이 있으면 그대로 돌려준다.
			if (std::shared_ptr<Texture> loaded = iter->second.lock())
			{
				return loaded;
			}
		}

		std::shared_ptr<Texture> texture = m_renderer->CreateTexture(path);
		if (texture != nullptr)
		{
			m_textures[path] = texture;
		}
		return texture;
	}
}
