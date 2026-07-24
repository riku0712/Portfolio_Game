//#include "Enemy.h"
//#include "Material.h"
//#include "Texture.h"
//#include "EnemyAction.h"
//#include "HPControl.h"
//#include "Game.h"
//#include "TimeManager.h"
//#include "PlayerSpeedManager.h"
//#include "ScoreManager.h"
//#include "StaticMesh.h"
//#include "DrawingSetting.h"
//#include "RenderAssetsContainer.h"
//
//#include "SoundManager.h"
//#include "RandomWalk.h"
//#include "Player.h"
//
//Enemy::Enemy(EnemyBreed enemyBreed)
//	: m_EnemyBreed(enemyBreed)
//	, m_IsKnockback(false)
//	, m_KnockbackPower(0.0f)
//	, m_IsInvincibility(false)
//	, m_InvincibilityCnt(0.0f)
//{
//}
//
//Enemy::~Enemy()
//{
//}
//
//// 初期化
//void Enemy::Init()
//{
//	// HP設定
//	int maxHP = m_EnemyBreed.GetMaxHP();
//	m_HPControl = std::make_unique<HPControl>(maxHP);
//
//	// 当たり判定設定
//	m_BoxCollision.max = { 1.0f, 2.0f, 1.0f };
//	m_BoxCollision.min = { -1.0f, 0.0f, -1.0f };
//
//	// 描画関係の初期化
//	{
//		std::string assetsName = m_EnemyBreed.GetAssetsName();
//		const RenderAsset& assets = RenderAssetsContainer::GetInstance().GetAssets(assetsName);
//
//		m_MeshRenderer = assets.mesh_renderer;
//
//		// シェーダオブジェクト生成
//		m_Shader = assets.shader;
//
//		// サブセット情報取得
//		m_Subsets = assets.subsets;
//
//		// テクスチャ情報取得
//		m_Textures = assets.textures;
//
//		// マテリアル設定
//		m_Materials = assets.materials;
//	}
//
//	// 行動の初期化
//	{
//		float speed = m_EnemyBreed.GetSpeed();
//		// ランダム歩行
//		auto randomWalk = std::make_unique<RandomWalk>(m_Transform);
//		randomWalk->SetSpeed(speed);
//		SetAction(std::move(randomWalk));
//	}
//}
//
//// 更新
//void Enemy::Update()
//{
//	// プレイヤーと衝突したかどうか
//	if (IsHitPlayer())
//	{
//		SoundManager::GetInstance().Play(HIT_SOUND);
//		// 衝突していたらダメージを受ける
//		m_HPControl->Damage();
//		// 無敵状態開始
//		StartInvincibility();
//		// ノックバック開始
//		StartKnockback();
//	}
//
//	// 無敵状態処理
//	Invincibility();
//	// ノックバック処理
//	Knockback();
//
//	// 死亡したかどうかの判定
//	if (m_HPControl->IsDead())
//	{
//		SoundManager::GetInstance().Play(DEAD_SOUND);
//		// 死亡
//		Dead();
//		// 行動を更新せずに終了
//		return;
//	}
//
//	// 行動更新
//	ActionUpdate();
//}
//
//// 描画
//void Enemy::Draw(Camera* cam)
//{
//	drawingSetting::RenderContext renderContext = { cam, &m_Shader,&m_MeshRenderer };
//	drawingSetting::MeshDrawData meshDrawData = { m_Transform, &m_Subsets, &m_Materials, &m_Textures };
//
//	drawingSetting::DrawMesh3D(&renderContext, meshDrawData);
//}
//
//// 終了
//void Enemy::Uninit()
//{
//
//}
//
//// 行動設定
//void Enemy::SetAction(std::unique_ptr<EnemyAction> enemyAction)
//{
//	m_EnemyAction.emplace_back(std::move(enemyAction));
//}
//
//// 行動更新
//void Enemy::ActionUpdate()
//{
//	for (int i = 0; i < m_EnemyAction.size(); ++i)
//	{
//		// 行動を更新
//		m_EnemyAction[i].get()->Update();
//	}
//}
//
//// プレイヤーと衝突したかどうか
//bool Enemy::IsHitPlayer()
//{
//	// 無敵状態なら衝突しない
//	if (m_IsInvincibility)
//	{
//		return false;
//	}
//
//	// プレイヤー取得
//	Player* player = ObjectContainer::GetInstance().GetObjectByID<Player>(m_playerID);
//	// プレイヤーが存在するなら
//	if (player)
//	{
//		// プレイヤーがチャージ中なら衝突しない
//		if (player->GetIsCharging())
//		{
//			return false;
//		}
//
//		// プレイヤーの当たり判定取得
//		Collision::AABB playerCollision = player->GetBoxCollision();
//		// エネミーの当たり判定取得
//		Collision::AABB enemyCollision = m_BoxCollision;
//
//		// プレイヤーの位置取得
//		DirectX::SimpleMath::Vector3 playerPos = player->GetPosition();
//		// エネミーの位置取得
//		DirectX::SimpleMath::Vector3 enemyPos = m_Transform.position;
//
//		// 当たり判定位置を更新
//		playerCollision.min += playerPos;
//		playerCollision.max += playerPos;
//		enemyCollision.min += enemyPos;
//		enemyCollision.max += enemyPos;
//
//		return Collision::CheckHit(enemyCollision, playerCollision);
//	}
//	return false;
//}
//
//// 無敵状態処理
//void Enemy::Invincibility()
//{
//	if (m_IsInvincibility)
//	{
//		const double deltaTime = TimeManager::GetInstance().GetDeltaTime();	// デルタタイム
//
//		constexpr double invincibilityInterval = 0.5f;	// 無敵時間（秒）
//		m_InvincibilityCnt += deltaTime;
//
//		if (m_InvincibilityCnt >= invincibilityInterval)
//		{
//			// 無敵状態を解除
//			m_IsInvincibility = false;
//		}
//
//	}
//}
//
//// ノックバック開始
//void Enemy::StartKnockback()
//{
//	m_IsKnockback = true;
//
//	// ノックバック力をプレイヤーの速度に応じて設定
//	float playerSpeed = PlayerSpeedManager::GetInstance().GetPlayerSpeed();
//	m_KnockbackPower = playerSpeed * 3.0f;
//}
//
//// ノックバック
//void Enemy::Knockback()
//{
//	if (m_IsKnockback)
//	{
//		const double deltaTime = TimeManager::GetInstance().GetDeltaTime();	// デルタタイム
//
//		// プレイヤー取得
//		Player* player = ObjectContainer::GetInstance().GetObjectByID<Player>(m_playerID);
//		// プレイヤーが存在するなら
//		if (player)
//		{
//			// エネミーの位置取得
//			DirectX::SimpleMath::Vector3 pos = GetPosition();
//			// プレイヤーの回転取得
//			DirectX::SimpleMath::Vector3 rot = player->GetRotation();
//
//			// 左右
//			const float yaw = rot.y;
//			const float dirX = std::sin(yaw);
//			const float dirZ = std::cos(yaw);
//
//			double step = m_KnockbackPower * deltaTime;	// 1秒あたりの移動量
//
//			// プレイヤーの向いている方向に移動
//			pos.x -= dirX * (float)step;
//			pos.z -= dirZ * (float)step;
//
//			// 範囲制限
//			constexpr float posX_limit = 70.0f;
//			constexpr float posZ_limit = 70.0f;
//			pos.x = std::clamp(pos.x, -posX_limit, posX_limit);
//			pos.z = std::clamp(pos.z, -posZ_limit + 5.0f, posZ_limit);
//
//			// 対象の位置設定
//			SetPosition(pos);
//
//			// ノックバック力減少
//			m_KnockbackPower--;
//			// ノックバック力が0以下になったらノックバック終了
//			if (m_KnockbackPower <= 0)
//			{
//				m_IsKnockback = false;
//			}
//		}
//	}
//}
//
//// 死亡
//void Enemy::Dead()
//{
//	// スコア加算
//	ScoreManager::GetInstance().AddScore(1);
//	// 行動全削除
//	m_EnemyAction.clear();
//	// 死亡している状態にする
//	m_IsDead = true;
//}