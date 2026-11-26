#include "Scene.h"

MK::Scene::Scene()
	: m_gameObjects{}
{
	
}

MK::Scene::~Scene()
{
}

void MK::Scene::Init()
{
}

void MK::Scene::Update()
{
	for (GameObject* obj : m_gameObjects)
	{
		obj->Update();
	}
}

void MK::Scene::LateUpdate()
{
	for (GameObject* obj : m_gameObjects)
	{
		obj->LateUpdate();
	}
}

void MK::Scene::Render(HDC hdc)
{
	for (GameObject* obj : m_gameObjects)
	{
		obj->Render(hdc);
	}
}
