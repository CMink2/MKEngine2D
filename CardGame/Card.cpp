#include "Card.h"
#include "MKEngine/Renderer.h"

namespace
{
	const float CardWidth = 200.0f;
	const float CardHeight = 280.0f;
}

MK::Card::Card(int cost, const std::wstring& name, const std::wstring& description, const Color& artColor)
	: m_cost(cost), m_name(name), m_description(description), m_artColor(artColor)
{
	SetWidth(CardWidth);
	SetHeight(CardHeight);
	//카드 바탕색
	GetComponent<SpriteRenderer>()->SetColor({ 0.93f, 0.88f, 0.78f, 1.0f });
}

void MK::Card::Render(Renderer& renderer)
{
	//모두 같은 Placement로 그려서 카드가 돌거나 커져도 함께 움직인다. 좌표는 카드 가운데 기준.
	const Placement placement = GetComponent<Transform>()->GetPlacement();
	const Color ink = { 0.15f, 0.12f, 0.10f, 1.0f };

	//그림자와 테두리
	renderer.DrawRect({ -98.0f, -134.0f, 208.0f, 288.0f }, placement, { 0.0f, 0.0f, 0.0f, 0.35f });
	renderer.DrawRect({ -104.0f, -144.0f, 208.0f, 288.0f }, placement, ink);
	//바탕 (SpriteRenderer)
	GameObject::Render(renderer);
	//그림 칸
	renderer.DrawRect({ -88.0f, -92.0f, 176.0f, 110.0f }, placement, m_artColor);
	//비용
	renderer.DrawRect({ -112.0f, -152.0f, 44.0f, 44.0f }, placement, { 0.16f, 0.35f, 0.65f, 1.0f });

	TextStyle style;
	style.horizontal = TextAlign::Center;
	style.vertical = TextAlign::Center;

	style.bold = true;
	style.size = 26.0f;
	renderer.DrawString(std::to_wstring(m_cost), { -112.0f, -152.0f, 44.0f, 44.0f }, placement, style);

	style.size = 22.0f;
	style.color = ink;
	renderer.DrawString(m_name, { -66.0f, -136.0f, 160.0f, 40.0f }, placement, style);

	style.bold = false;
	style.size = 17.0f;
	renderer.DrawString(m_description, { -86.0f, 26.0f, 172.0f, 104.0f }, placement, style);
}
