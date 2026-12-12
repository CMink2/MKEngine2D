#include "SceneManager.h"
#include "SceneLoader.h"

namespace MK 
{
	//초기화 해주기.
	std::map<std::wstring, Scene*> SceneManager::mScenes = {};
	Scene* SceneManager::activeScene = nullptr;

	void SceneManager::Init()
	{		
		//Scene 꼭 여기서 불러와야됨.
		LoadScene();

		//활성화 Scene 초기화.
		auto iter = mScenes.find(L"PlayScene");
		if (iter == mScenes.end())
		{
			MessageBox(nullptr, L"Init 단계에서 활성화된 창이 없습니다.", L"Scene 이름 오류", MB_OK);
			return;
		}
		else
		{
			activeScene = mScenes[L"PlayScene"];
			activeScene->Init();
		}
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
}