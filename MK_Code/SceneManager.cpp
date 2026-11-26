#include "SceneManager.h"

namespace MK 
{
	//초기화 해주기.
	std::vector<Scene*> SceneManager::mScenes = {};
	Scene* SceneManager::activeScene = nullptr;
	void SceneManager::Init()
	{

	}

	void SceneManager::Update()
	{
		for (Scene* currentscene : mScenes)
		{
			currentscene->Update();
		}
	}

	void SceneManager::LateUpdate()
	{
		for (Scene* currentscene : mScenes)
		{
			currentscene->LateUpdate();
		}
	}

	void SceneManager::Render(HDC hdc)
	{
		for (Scene* currentscene : mScenes)
		{
			currentscene->Render(hdc);
		}
	}
}