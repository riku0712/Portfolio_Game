//#include "Player.h"
//#include "Material.h"
//#include "Texture.h"
//#include "StaticMesh.h"
//#include "DrawingSetting.h"
//#include "input.h"
//#include "TimeManager.h"
//#include "PlayerSpeedManager.h"
//#include <algorithm>
//#include "Game.h"
//#include "SoundManager.h"
//#include "RenderAssetsContainer.h"
//
//#include "debug//DebugManager.h"
//
//Player:: Player() 
//	: m_PlayerStatus(20.0f, 10.0f, 2.0f, 0.25f)
//	, m_IsCharging(false)
//	, m_ChargeCnt(0.0f)
//	, m_ChargStacks(0.0f)
//	, m_IsDash(false)
//	, m_DashPower(0.0f)
//	, m_SpeedFactor(1.0f)
//{
//}
//
//// 初期化
//void Player::Init()
//{
//	DebugManager::GetInstance().SetDebugTarget(&m_IsCharging, "m_IsCharging");
//	DebugManager::GetInstance().SetDebugTarget(&m_DashPower, "m_DashPower");
//	DebugManager::GetInstance().SetDebugTarget(&m_ChargeCnt, "m_ChargeCnt");
//
//	SoundManager::GetInstance().Play(ENGINE_SOUND);
//	SoundManager::GetInstance().Play(ENGINE_SOUND_2);
//	SoundManager::GetInstance().Stop(ENGINE_SOUND_2);
//
//	// 当たり判定設定
//	m_BoxCollision.max = { 1.5f, 2.0f, 1.5f };
//	m_BoxCollision.min = { -1.5f, 0.0f, -1.5f };
//
//	// 描画関係の初期化
//	{
//		const RenderAsset& assets = RenderAssetsContainer::GetInstance().GetAssets("Player");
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
//}
//
//// 更新
//void Player::Update()
//{
//	// 前進
//	GoForward();
//	// 回転	
//	Turning();
//	// チャージ
//	Charge();
//
//	// 範囲外に出たら死亡（ゲームオーバー）
//	constexpr float posX_limit = 75.0f;
//	constexpr float posZ_limit = 75.0f;
//	const float posX = m_Transform.position.x;
//	const float posZ = m_Transform.position.z;
//	if (posX > posX_limit - 5.0f || posX < -posX_limit || posZ > posZ_limit || posZ < -posZ_limit + 5.0f)
//	{
//		m_IsDead = true;
//	}
//}
//
//// 描画
//void Player::Draw(Camera* cam)
//{
//	drawingSetting::RenderContext renderContext = { cam, &m_Shader,&m_MeshRenderer };
//	drawingSetting::MeshDrawData meshDrawData = { m_Transform, &m_Subsets, &m_Materials, &m_Textures };
//
//	drawingSetting::DrawMesh3D(&renderContext, meshDrawData);
//}
//
//// 終了
//void Player::Uninit()
//{
//	DebugManager::GetInstance().DeleteDebugTarget(&m_IsCharging);
//	DebugManager::GetInstance().DeleteDebugTarget(&m_DashPower);
//	DebugManager::GetInstance().DeleteDebugTarget(&m_ChargeCnt);
//}
//
//// 前進
//void Player::GoForward()
//{
//	const double deltaTime = TimeManager::GetInstance().GetDeltaTime();	// デルタタイム
//
//	// 基本速度
//	const float defaultSpeed = m_PlayerStatus.DefaultSpeed;
//	// 加速度合
//	const float acceleration = m_PlayerStatus.AccelerationPower * m_DashPower;
//
//	// 左右
//	const float yaw = m_Transform.rotation.y;
//	const float dirX = std::sin(yaw);
//	const float dirZ = std::cos(yaw);
//
//	const double playerSpeed = acceleration + defaultSpeed;			// プレイヤーの速度
//	PlayerSpeedManager::GetInstance().SetPlayerSpeed(playerSpeed);	// プレイヤーの速度設定
//	float step = playerSpeed * deltaTime;	// 1秒あたりの移動量
//	constexpr float brakePower = 0.5f;	// 減速時にかかる力
//
//	// チャージしているならば減速し、最終的に停止する
//	if (m_IsCharging)
//	{
//		m_SpeedFactor -= brakePower * deltaTime;
//		if (0.0f >= m_SpeedFactor)
//		{
//			m_SpeedFactor = 0.0f;
//		}
//	}
//	else
//	{
//		m_SpeedFactor += brakePower * deltaTime;
//		if (1.0f <= m_SpeedFactor)
//		{
//			m_SpeedFactor = 1.0f;
//		}
//	}
//
//	if (acceleration <= 0.0f)
//	{
//		step *= m_SpeedFactor;
//	}
//	if (0.0f > step)
//	{
//		step = 0.0f;
//	}
//
//	// プレイヤーの向いている方向に前進
//	m_Transform.position.x -= dirX * step;
//	m_Transform.position.z -= dirZ * step;
//}
//
//// 旋回
//void Player::Turning()
//{
//	const double deltaTime = TimeManager::GetInstance().GetDeltaTime();	// デルタタイム
//
//	// 旋回速度
//	const float TurningSpeed = m_PlayerStatus.TurningSpeed;
//
//	if (Input::GetInstance().GetKeyPress(VK_A) || Input::GetInstance().GetKeyPress(VK_LEFT))
//	{
//		m_Transform.rotation.y -= TurningSpeed * deltaTime;
//	}
//	if (Input::GetInstance().GetKeyPress(VK_D) || Input::GetInstance().GetKeyPress(VK_RIGHT))
//	{
//		m_Transform.rotation.y += TurningSpeed * deltaTime;
//	}
//}
//
//// チャージ
//void Player::Charge()
//{
//	const double deltaTime = TimeManager::GetInstance().GetDeltaTime();	// デルタタイム
//
//	constexpr float maxChargStackst = 16.0f;	// 最大チャージ量
//
//	// スペースが押されており、ダッシュ力が0.0f以下でなければチャージ
//	m_IsCharging = Input::GetInstance().GetKeyPress(VK_SPACE) && m_DashPower <= 0.0f;
//
//	if (m_IsCharging)
//	{
//		// ChargeSpeed秒ごとに、チャージ量を1ずつ溜める
//		// 最大チャージ量以上になったら溜めるのをやめる
//		if (m_ChargeCnt == 0)
//		{
//			SoundManager::GetInstance().Play(STOP_SOUND);
//			m_ChargeCnt = 1;
//		}
//		SoundManager::GetInstance().Stop(ENGINE_SOUND_2);
//		SoundManager::GetInstance().Stop(ENGINE_SOUND);
//		m_ChargeCnt += deltaTime;
//		if (m_ChargeCnt >= m_PlayerStatus.ChargeSpeed && m_ChargStacks < maxChargStackst)
//		{
//			m_ChargStacks++;
//			m_ChargeCnt = deltaTime;
//		}
//	}
//	else
//	{
//		if (m_ChargeCnt > 0.0f)
//		{
//			SoundManager::GetInstance().Pause(ENGINE_SOUND_2);
//			// チャージ量をダッシュ力に代入
//			m_DashPower = m_ChargStacks;
//
//			// ダッシュ開始
//			m_IsDash = true;
//		}
//		m_ChargStacks = 0.0f;
//		m_ChargeCnt = 0.0f;
//
//		// チャージ量が0以下になるまで減少
//		if (m_DashPower <= 0.0f)
//		{
//			if (m_IsDash)
//			{
// 				SoundManager::GetInstance().Stop(ENGINE_SOUND_2);
//				SoundManager::GetInstance().Pause(ENGINE_SOUND);
//			}
//			// ダッシュ終了
//			m_IsDash = false;
//
//			m_DashPower = 0.0f;
//		}
//		else
//		{
//			m_DashPower -= 0.05f;
//		}
//	}
//}