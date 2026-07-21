#include "Stage1Scene.h"
#include "Game.h"
#include "Input.h"
#include "Ground.h"
#include "Texture2D.h"
#include "TimeManager.h"
#include "sound.h"
#include "PlayerFollowingCamera.h"
#include "EnemyFactory.h"
#include "SceneManager.h"

#include "Player.h"
#include "Enemy.h"

using namespace DirectX::SimpleMath;

// コンストラクタ
Stage1Scene::Stage1Scene()
{
	Init();
}

// デストラクタ
Stage1Scene::~Stage1Scene()
{
	Uninit();
}

// 初期化
void Stage1Scene::Init()
{
	// カメラを設定
	m_Cameras.emplace_back(std::make_unique<PlayerFollowingCamera>());


	m_playerID = ObjectManager::GetInstance().AddObject<Player>();
	Player* player = ObjectManager::GetInstance().GetObjectPtr<Player>(m_playerID);
	// プレイヤーの初期位置
	player->SetPosition({ 0.0f, 3.75f, 0.0f });

	ObjectManager::GetInstance().AddObject<Ground>();

	Game::GetInstance().GetSound()->Play(STAGE_BGM);
	Game::GetInstance().GetSound()->Play(HIGHSPEED_BGM);
	Game::GetInstance().GetSound()->Stop(HIGHSPEED_BGM);

	ObjectID id = ObjectManager::GetInstance().AddObject<Texture2D>();
	Texture2D* pt(ObjectManager::GetInstance().GetObjectPtr<Texture2D>(id));
	pt->SetTexture("assets/texture/Text.png");
	pt->SetPosition(370.0f, -320.0f, 0.0f);
	pt->SetRotation(0.0f, 0.0f, 0.0f);
	pt->SetScale(500.0f, 80.0f, 0.0f);

	m_SpawnCnt = 0.0f;
	m_TimeCnt = 0.0f;
}

//更新
void Stage1Scene::Update()
{
	const double deltaTime = TimeManager::GetInstance().GetDeltaTime();	// デルタタイム

	constexpr float spawnInterval = 1.5f;	// エネミー生成の間隔（秒）
	m_SpawnCnt += deltaTime;
	m_TimeCnt += deltaTime;

	// 一定時間ごとにエネミー生成
	if (m_SpawnCnt >= spawnInterval)
	{
		EnemyBreed enemyBreed(EnemyFactory::GetInstance().GetEnemyBreed("zako"));
		m_enemyIDs.emplace_back(ObjectManager::GetInstance().AddObject<Enemy>(enemyBreed));
		Enemy* enemy = ObjectManager::GetInstance().GetObjectPtr<Enemy>(m_enemyIDs.back());
		enemy->SetPosition({ 0.0f, 3.75f, 0.0f });
		enemy->SetPlayerID(m_playerID);
		m_SpawnCnt = 0.0f;
	}

	constexpr float timeLimit = 60.0f;	// ステージ制限時間（秒）

	// 制限時間の半分を過ぎたらBGMを変える
	if (m_TimeCnt >= timeLimit * 0.5f)
	{
		Game::GetInstance().GetSound()->Stop(STAGE_BGM);
		Game::GetInstance().GetSound()->Resume(HIGHSPEED_BGM);
	}

	Player* player = ObjectManager::GetInstance().GetObjectPtr<Player>(m_playerID);
	// プレイヤーが死亡するか制限時間が過ぎたらリザルトシーンへ
	if (player->GetIsDead() || m_TimeCnt >= timeLimit)
	{
		SceneManager::GetInstance().NextScene(SceneName::RESULT);
		m_TimeCnt = 0.0f;
		return;
	}

	// 死亡している敵を削除
	for (int i = 0; i < m_enemyIDs.size();)
	{
		auto* enemy = ObjectManager::GetInstance().GetObjectPtr<Enemy>(m_enemyIDs[i]);
		// 敵が存在しており、その敵が死亡しているならば削除
		if (enemy && enemy->GetIsDead())
		{
			ObjectManager::GetInstance().DeleteObject(m_enemyIDs[i]);
			std::swap(m_enemyIDs[i], m_enemyIDs.back());
			m_enemyIDs.pop_back();
		}
		else
		{
			++i;
		}
	}
}

// 終了処理
void Stage1Scene::Uninit()
{
	m_enemyIDs.clear();
}
