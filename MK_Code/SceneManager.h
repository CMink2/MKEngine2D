#pragma once
#include "Commoninclude.h"
#include "Scene.h"
#include <map>
namespace MK
{
	class SceneManager
	{
	public:
        template <typename T>
		static Scene* CreateScene(const std::wstring& name)
		{
			//같은 이름이 이미 있으면 map에 들어가지 못하니 만들지 않는다.
			if (mScenes.find(name) != mScenes.end())
			{
				MessageBox(nullptr, L"이미 있는 Scene 이름입니다.", L"Scene 이름 오류", MB_OK);
				return nullptr;
			}

			std::unique_ptr<Scene> scene = std::make_unique<T>();
			scene->SetName(name);

			//소유권은 mScenes가 가진다. 반환값은 참조용이니 delete 하면 안된다.
			Scene* result = scene.get();
			mScenes.insert(std::make_pair(name, std::move(scene)));

			return result;
		}
		static void Init();
		static void Update();
		static void LateUpdate();
		static void Render(HDC hdc);
		static void Release();	//모든 Scene 해제. GdiplusShutdown 전에 불러야 한다.

		static void ChangeScene(const std::wstring& name);
	private:
		static std::map<std::wstring, std::unique_ptr<Scene>> mScenes;
		static Scene* activeScene;	//mScenes가 소유한 Scene을 가리키기만 한다.
	};
}


