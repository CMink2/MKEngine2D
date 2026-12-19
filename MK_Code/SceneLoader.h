#pragma once
#include "SceneManager.h"
#include "PlayScene.h"
#include "TitleScene.h"

namespace MK 
{
	void LoadScene()
	{
		MK::SceneManager::CreateScene<MK::TitleScene>(L"TitleScene");
		MK::SceneManager::CreateScene<MK::PlayScene>(L"PlayScene");
	}
}