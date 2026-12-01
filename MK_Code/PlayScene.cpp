#include "PlayScene.h"

MK::PlayScene::PlayScene()
{
	AddGameObject(new Player());
}

MK::PlayScene::~PlayScene()
{

}
