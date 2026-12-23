#include "SpriteRenderer.h"
//실제 게임 오브젝트 관련 함수를 사용해야 하니 전방선언만으로 부족해서 include 한다.
#include "ErrorMessage.h"
#include "GameObject.h"
#include "Renderer.h"
#include "Texture.h"
#include "TextureManager.h"

MK::SpriteRenderer::SpriteRenderer()
	: m_pivot(0.5f, 0.5f)
{
}

MK::SpriteRenderer::~SpriteRenderer()
{
}

void MK::SpriteRenderer::Render(Renderer& renderer)
{
	//크기를 따로 정하지 않았으면 이미지 크기를 쓴다.
	float width = GetGameObject().GetWidth();
	float height = GetGameObject().GetHeight();
	if (m_texture != nullptr && width <= 0.0f && height <= 0.0f)
	{
		width = (float)m_texture->GetWidth();
		height = (float)m_texture->GetHeight();
	}

	const Rect rect = { -width * m_pivot.GetX(), -height * m_pivot.GetY(), width, height };
	const Placement placement = GetGameObject().GetComponent<Transform>()->GetPlacement();
	if (m_texture != nullptr)
	{
		renderer.DrawSprite(*m_texture, rect, placement, m_color);
	}
	else
	{
		renderer.DrawRect(rect, placement, m_color);
	}
}

bool MK::SpriteRenderer::ImageLoad(const std::wstring& path)
{
	std::shared_ptr<Texture> texture = TextureManager::Load(path);
	if (texture == nullptr)
	{
		ShowError(L"이미지를 불러오지 못했습니다.\n" + path, L"이미지 로드 오류");
		return false;
	}

	m_texture = std::move(texture);
	return true;
}
