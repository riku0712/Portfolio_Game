#include <algorithm>
#include <random>
#define _USE_MATH_DEFINES
#include <cmath>
#include "RandomWalk.h"
#include "TimeManager.h"

std::mt19937 rng{ std::random_device{}() };						// 乱数エンジン
std::uniform_real_distribution<float> rotDist(-180.0f, 180.0f);	// 回転用乱数分布

RandomWalk::RandomWalk(Transform& targetTransform)
	: EnemyAction(targetTransform)
	, m_Speed(1.0f)
	, m_ChangeCnt(0.0f)
{
}

// 更新
void RandomWalk::Update()
{
	const float deltaTime = TimeManager::GetInstance().GetDeltaTime();	// デルタタイム

	// 対象の位置取得
	DirectX::SimpleMath::Vector3 pos = GetTargetPosition();
	// 対象の回転取得
	DirectX::SimpleMath::Vector3 rot = GetTargetRotation();

	// ランダムに方向転換
	constexpr float changeInterval = 2.5f;	// 方向転換の間隔（秒）
	m_ChangeCnt += deltaTime;
	
	if (m_ChangeCnt >= changeInterval)
	{
		// ランダムに方向転換
		rot.y += rotDist(rng) * (M_PI / 180.0f);
		m_ChangeCnt = 0.0f;
	}


	// 左右
	const float yaw = rot.y;
	const float dirX = std::sin(yaw);
	const float dirZ = std::cos(yaw);

	float step = m_Speed * deltaTime;	// 1秒あたりの移動量

	// プレイヤーの向いている方向に前進
	pos.x -= dirX * step;
	pos.z -= dirZ * step;

	// 範囲制限
	constexpr float posX_limit = 70.0f;
	constexpr float posZ_limit = 70.0f;
	pos.x = std::clamp(pos.x, -posX_limit, posX_limit);
	pos.z = std::clamp(pos.z, -posZ_limit + 5.0f, posZ_limit);

	// 対象の位置設定
	SetTargetPosition(pos);
	// 対象の回転設定
	SetTargetRotation(rot);
}