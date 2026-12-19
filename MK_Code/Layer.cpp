#include "Layer.h"

MK::Layer::Layer()
{
}

MK::Layer::~Layer()
{
	for (GameObject* obj : m_gameObjects)
	{
		delete obj;
	}
}

void MK::Layer::Init()
{
	for (GameObject* obj : m_gameObjects)
	{
		obj->Init();
	}
}

void MK::Layer::Update()
{
	for (GameObject* obj : m_gameObjects)
	{
		obj->Update();
	}
}

void MK::Layer::Render(HDC hdc)
{
	for (GameObject* obj : m_gameObjects)
	{
		obj->Render(hdc);
	}
}

void MK::Layer::LateUpdate()
{
	for (GameObject* obj : m_gameObjects)
	{
		obj->LateUpdate();
	}
}

void MK::Layer::AddGameObject(GameObject* obj)
{
	m_gameObjects.push_back(obj);
}

