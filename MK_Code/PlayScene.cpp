#include "PlayScene.h"

MK::PlayScene::PlayScene()
{
	//¹è°æ ¾À ¸ÕÀú µé¾î°¡¾ßµÊ.
	m_backGroundImage = new GameObject();
	m_backGroundImage->GetComponent<SpriteRenderer>()->ImageLoad(L"../MK_Code/Image/SceneImage/SceneImage_titleBackGround.png");
	AddGameObject(m_backGroundImage, LayerType::Background);

	m_player = new Player();
	AddGameObject(m_player, LayerType::Player);
}

MK::PlayScene::~PlayScene()
{

}
