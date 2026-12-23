#include "SceneLoader.h"
#include "MKEngine/SceneManager.h"
#include "PlayScene.h"
#include "TitleScene.h"

namespace MK
{
	void LoadScene()
	{
		SceneManager::CreateScene<TitleScene>(L"TitleScene");
		SceneManager::CreateScene<PlayScene>(L"PlayScene");
	}
}
