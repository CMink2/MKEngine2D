#include "Scene.h"

MK::Scene::Scene()
	: m_gameObjects{}
{
	
}

MK::Scene::~Scene()
{
	for(GameObject* obj : m_gameObjects)
	{
		delete obj;
	}
}

void MK::Scene::Init()
{
	for (GameObject* obj : m_gameObjects)
	{
		obj->Init();
	}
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

void MK::Scene::AddGameObject(GameObject* obj)
{
	if (obj == nullptr)
	{
		MessageBox(nullptr, L"게임 오브젝트가 nullptr입니다.", L"GameObject 추가 오류", MB_OK);
		return;
	}
	m_gameObjects.push_back(obj);
}
