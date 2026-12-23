#include "SceneManager.h"

namespace MK 
{
	//초기화 해주기.
	std::map<std::wstring, std::unique_ptr<Scene>> SceneManager::mScenes = {};
	Scene* SceneManager::activeScene = nullptr;

	void SceneManager::Start(const std::wstring& firstSceneName)
	{
		for (auto& pair : mScenes)
		{
			// pair.first  : 키   (std::wstring, 씬 이름)
			// pair.second : 값   (std::unique_ptr<Scene>)
			pair.second->Init();
		}

		//첫 Scene으로 들어간다.
		ChangeScene(firstSceneName);
	}

	void SceneManager::Update()
	{
		if (activeScene == nullptr)
		{
			MessageBox(nullptr, L"활성화 된 창이 없습니다.", L"SceneManager 오류", MB_OK);
			return;
		}

		activeScene->Update();
	}

	void SceneManager::LateUpdate()
	{
		if (activeScene == nullptr)
		{
			MessageBox(nullptr, L"활성화 된 창이 없습니다.", L"SceneManager 오류", MB_OK);
			return;
		}

		activeScene->LateUpdate();
	}

	void SceneManager::Render(HDC hdc)
	{
		if (activeScene == nullptr)
		{
			MessageBox(nullptr, L"활성화 된 창이 없습니다.", L"SceneManager 오류", MB_OK);
			return;
		}

		activeScene->Render(hdc);
	}

	void SceneManager::Release()
	{
		if (activeScene != nullptr)
		{
			activeScene->OnExit();
			activeScene = nullptr;
		}

		//Scene -> Layer -> GameObject -> Component 순으로 같이 해제된다.
		mScenes.clear();
	}

	void SceneManager::ChangeScene(const std::wstring& name)
	{
		auto iter = mScenes.find(name);
		if (iter == mScenes.end())
		{
			MessageBox(nullptr, L"선택된 창이 없습니다.", L"Scene 이름 오류", MB_OK);
			return;
		}
		else
		{
			if (activeScene != nullptr)
			{
				activeScene->OnExit();
			}
			activeScene = iter->second.get();
			activeScene->OnEnter();
		}
	}
}