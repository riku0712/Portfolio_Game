#include "SceneManager.h"
#include "SceneBase.h"
#include "Camera.h"

#include "TitleScene.h"
#include "Stage1Scene.h"
#include "ResultScene.h"

SceneManager::SceneManager()
{
}
SceneManager::~SceneManager()
{
	// カメラ削除（一旦）
	m_current_scene.get()->GetCamera()->Uninit();
}

void SceneManager::Init()
{
	// タイトルシーンで初期化
	m_current_scene = std::make_unique<TitleScene>();
	m_current_scene.get()->Init();
	// カメラ初期化（一旦）
	m_current_scene.get()->GetCamera()->Init();
}

// シーン遷移を予約
void SceneManager::NextScene(SceneName name)
{
	m_next_scene = name;	// 予約
}

// 更新
void SceneManager::Update()
{
	m_current_scene->Update();

	// カメラ更新（一旦）
	m_current_scene.get()->GetCamera()->Update();
}

// Update完了後に更新
void SceneManager::LateUpdate()
{
	m_current_scene->Update();

	// カメラ更新（一旦）
	m_current_scene.get()->GetCamera()->Update();

	// シーンが予約されているならシーン遷移を行う
	if (m_next_scene.has_value())
	{
		LoadScene();
	}
}

// 時間停止を受けない更新
void SceneManager::NonStopUpdate()
{
	m_current_scene->Update();

	// カメラ更新（一旦）
	m_current_scene.get()->GetCamera()->Update();
}

Camera* SceneManager::GetCamera()
{
	return m_current_scene.get()->GetCamera();
}

// シーン遷移
void SceneManager::LoadScene()
{
	// すべてのオブジェクトを削除する
	ObjectContainer::GetInstance().DeleteAllObjects();

	// 予約されたシーンへ遷移
	switch (m_next_scene.value())
	{
	case SceneName::TITLE:
		m_current_scene = std::make_unique<TitleScene>();
		break;
	case SceneName::STAGE_SELECT:

		break;
	case SceneName::GAME:
		m_current_scene = std::make_unique<TitleScene>();
		break;
	case SceneName::RESULT:
		m_current_scene = std::make_unique<TitleScene>();
		break;
	}

	// 予約がない状態にする
	m_next_scene.reset();
}
