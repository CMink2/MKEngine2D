#include "PlayScene.h"

MK::PlayScene::PlayScene()
{
	//배경 씬 먼저 들어가야됨.
	m_backGroundImage = new GameObject();
	m_backGroundImage->GetComponent<SpriteRenderer>()->ImageLoad(L"../MK_Code/Image/SceneImage/SceneImage_titleBackGround.png");
	AddGameObject(m_backGroundImage, LayerType::Background);

	m_player = new Player();
	AddGameObject(m_player, LayerType::Player);
}

MK::PlayScene::~PlayScene()
{

}
