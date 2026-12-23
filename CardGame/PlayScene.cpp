#include "PlayScene.h"
#include "Card.h"

MK::PlayScene::PlayScene()
{
	//배경은 왼쪽 위를 (0, 0)에 맞춘다.
	m_backGroundImage = new GameObject();
	m_backGroundImage->GetComponent<SpriteRenderer>()->ImageLoad(L"Image/SceneImage/SceneImage_titleBackGround.png");
	m_backGroundImage->GetComponent<SpriteRenderer>()->SetPivot(0.0f, 0.0f);
	AddGameObject(m_backGroundImage, LayerType::Background);

	m_player = new Player();
	AddGameObject(m_player, LayerType::Player);

	AddSampleHand();
}

MK::PlayScene::~PlayScene()
{

}

void MK::PlayScene::AddSampleHand()
{
	Card* cards[] =
	{
		new Card(1, L"타격", L"피해를 6 줍니다.", { 0.75f, 0.25f, 0.22f, 1.0f }),
		new Card(1, L"수비", L"방어도를 5 얻습니다.", { 0.25f, 0.45f, 0.75f, 1.0f }),
		new Card(2, L"강타", L"피해를 8 줍니다. 취약을 2 부여합니다.", { 0.80f, 0.45f, 0.15f, 1.0f }),
		new Card(0, L"집중", L"카드를 1장 뽑습니다.", { 0.35f, 0.60f, 0.35f, 1.0f }),
		new Card(3, L"월광", L"모든 적에게 피해를 20 줍니다.", { 0.45f, 0.35f, 0.70f, 1.0f }),
	};

	//가운데에서 멀수록 더 기울이고 조금 내려서 부채꼴로 놓는다.
	const int count = (int)(sizeof(cards) / sizeof(cards[0]));
	for (int i = 0; i < count; i++)
	{
		const float fromCenter = i - (count - 1) / 2.0f;
		Transform* transform = cards[i]->GetComponent<Transform>();
		transform->SetPosition(800.0f + fromCenter * 170.0f, 730.0f + fromCenter * fromCenter * 12.0f);
		transform->SetRotation(fromCenter * 6.0f);
		AddGameObject(cards[i], LayerType::UI);
	}
}
