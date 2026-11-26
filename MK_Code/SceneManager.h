#pragma once
#include "Commoninclude.h"
#include "Scene.h"
namespace MK
{
	class SceneManager
	{
	public:
		static void Init();
		static void Update();
		static void LateUpdate();
		static void Render(HDC hdc);
	private:
		static std::vector<Scene*> mScenes;
		static Scene* activeScene;
	};
}


