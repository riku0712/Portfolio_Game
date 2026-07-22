#include "Game.h"
#include "Renderer.h"
#include "input.h"
#include "debug//DebugManager.h"
#include "Object.h"
#include "Camera.h"
#include "sound.h"
#include "EnemyFactory.h"

#include "RenderAssetsContainer.h"
#include "ObjectContainer.h"
#include "SceneManager.h"

// コンストラクタ
Game::Game()
	: m_sound(std::make_unique<Sound>())
{
}

Game::~Game()
{
}

// 初期化
void Game::Init()
{
	// 描画初期化
	Renderer::Init();

	m_sound.get()->Init();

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
	SceneManager::GetInstance().LateUpdate();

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

	m_sound.get()->Uninit();
}