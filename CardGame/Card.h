#pragma once
#include "MKEngine/GameObject.h"

namespace MK
{
	//카드 한 장의 모습. 아직 보여주기만 하고 게임 규칙은 없다.
	class Card : public GameObject
	{
	public:
		Card(int cost, const std::wstring& name, const std::wstring& description, const Color& artColor);

		void Render(Renderer& renderer) override;
	private:
		int m_cost;
		std::wstring m_name;
		std::wstring m_description;
		Color m_artColor;	//그림이 생기기 전까지 그림 칸을 채울 색
	};
}
