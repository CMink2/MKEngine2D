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
			T* scene = new T();
			scene->SetName(name);
			
			mScenes.insert(std::make_pair(name, scene));

			return scene;
		}
		static void Init();
		static void Update();
		static void LateUpdate();
		static void Render(HDC hdc);

		static void ChangeScene(const std::wstring& name);
	private:
		static std::map<std::wstring, Scene*> mScenes;
		static Scene* activeScene;
	};
}


