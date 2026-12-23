#include "Scene.h"
#include "ErrorMessage.h"

MK::Scene::Scene()
	: m_layers{}
{
	// 레이어 개수만큼 칸을 미리 잡아 둔다. (End = 레이어 개수)
	m_layers.resize((int)LayerType::End);

	// 각 칸에 실제 레이어를 만들어 넣는다.
	for (int i = 0; i < (int)LayerType::End; i++)
	{
		m_layers[i] = new Layer();
	}
}

MK::Scene::~Scene()
{
	for(Layer* layer : m_layers)
	{
		delete layer;
	}
}

void MK::Scene::Init()
{
	for (Layer* layer : m_layers)
	{
		layer->Init();
	}
}

void MK::Scene::Update()
{
	for (Layer* layer : m_layers)
	{
		layer->Update();
	}
}

void MK::Scene::LateUpdate()
{
	for (Layer* layer : m_layers)
	{
		layer->LateUpdate();
	}
}

void MK::Scene::Render(Renderer& renderer)
{
	for (Layer* layer : m_layers)
	{
		layer->Render(renderer);
	}
}

void MK::Scene::OnEnter()
{

}

void MK::Scene::OnExit()
{
	
}

void MK::Scene::AddGameObject(GameObject* obj, LayerType layerType)
{
	if (obj == nullptr)
	{
		ShowError(L"게임 오브젝트가 nullptr입니다.", L"GameObject 추가 오류");
		return;
	}

	//지정된 타입에 레이어에 오브젝트 추가.
	m_layers[(int)layerType]->AddGameObject(obj);
}
