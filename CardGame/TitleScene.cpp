#include "TitleScene.h"
#include "MKEngine/SceneManager.h"
#include "MKEngine/MKInput.h"

MK::TitleScene::TitleScene()
	: m_backGround(nullptr)
{
	//배경 오브젝트. 레이어가 순서를 정해주니 추가 순서는 상관없다.
	m_backGround = new GameObject();
	m_backGround->GetComponent<SpriteRenderer>()->ImageLoad(L"Image/SceneImage/SceneImage_titleBackGround.png");
	m_backGround->GetComponent<SpriteRenderer>()->SetPivot(0.0f, 0.0f);
	AddGameObject(m_backGround, LayerType::Background);
}

MK::TitleScene::~TitleScene()
{
	//오브젝트는 Layer가 지운다. 여기서 delete 하면 두 번 지우게 된다.
}

void MK::TitleScene::Update()
{
	//부모(Scene)의 Update를 먼저 불러서 레이어, 오브젝트들이 업데이트되게 한다.
	Scene::Update();

	//N 키를 누른 순간 한 번만 PlayScene으로 교체.
	if (MKInput::GetKeyDown(KeyCode::N))
	{
		SceneManager::ChangeScene(L"PlayScene");
	}
}

void MK::TitleScene::OnEnter()
{
	Scene::OnEnter();
}

void MK::TitleScene::OnExit()
{
	Scene::OnExit();
}
