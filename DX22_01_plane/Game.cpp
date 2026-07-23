#include "Game.h"
#include "Renderer.h"
#include "input.h"
#include "debug//DebugManager.h"
#include "EnemyFactory.h"
#include "RenderAssetsContainer.h"
#include "ObjectContainer.h"
#include "SceneManager.h"

// 初期化
void Game::Init()
{
	// 描画初期化
	Renderer::Init();

	// すべてのアセットをロード
	RenderAssetsContainer::GetInstance().LoadAllAssets();
	// エネミーのリストを読み込む
	EnemyFactory::GetInstance().Load();
}

// 更新
void Game::Update()
{
	// 入力更新
	Input::GetInstance().Update();

	// シーン更新
	SceneManager::GetInstance().Update();

	// オブジェクト更新	
	const auto& objects = ObjectContainer::GetInstance().GetAllObjects();
	for (auto& o : objects)
	{
		if (o.object)
		{
			o.object->Update();
		}
	}
}

// Update完了後に更新
void Game::LateUpdate()
{
	SceneManager::GetInstance().LateUpdate();
	// オブジェクト更新	
	const auto& objects = ObjectContainer::GetInstance().GetAllObjects();
	for (auto& o : objects)
	{
		if (o.object)
		{
			//o.object->LateUpdate();
		}
	}
}

// 時間停止を受けない更新
void Game::NonStopUpdate()
{
	SceneManager::GetInstance().NonStopUpdate();
	// オブジェクト更新	
	const auto& objects = ObjectContainer::GetInstance().GetAllObjects();
	for (auto& o : objects)
	{
		if (o.object)
		{
			//o.object->NonStopUpdate();
		}
	}
}

// 描画
void Game::Draw()
{
	// 新規フレーム（Debug時のみ）
#if defined(DEBUG) || defined(_DEBUG)
	DebugManager::GetInstance().NewFrame();
#endif

	// 描画前処理
	Renderer::DrawStart();

	// オブジェクト描画
	const auto& objects = ObjectContainer::GetInstance().GetAllObjects();
	for (auto& o : objects)
	{
		if (o.object)
		{
			o.object->Draw(SceneManager::GetInstance().GetCamera());
		}
	}

	// デバッグ描画（Debug時のみ）
#if defined(DEBUG) || defined(_DEBUG)
	DebugManager::GetInstance().Draw();
#endif

	// 描画後処理
	Renderer::DrawEnd();
}

// 終了
void Game::Uninit()
{
	// デバッグ終了
	DebugManager::GetInstance().Uninit();

	// オブジェクトをすべて削除
	ObjectContainer::GetInstance().DeleteAllObjects();

	// 入力終了
	Input::GetInstance().Release();
	// 描画終了
	Renderer::Uninit();
}