#pragma once
#include "SceneManager.h"
#include "PlayScene.h"

namespace MK 
{
	void LoadScene()
	{
		MK::SceneManager::CreateScene<MK::PlayScene>(L"PlayScene");
	}
}