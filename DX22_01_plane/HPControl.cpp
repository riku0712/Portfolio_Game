#include "HPControl.h"
#include "PlayerSpeedManager.h"

HPControl::HPControl(int maxHP)
	: m_MaxHP(maxHP)
	, m_NowHP(maxHP)
{
}

// ダメージ
void HPControl::Damage()
{
	// プレイヤーの速度取得
	const float playerSpeed = PlayerSpeedManager::GetInstance().GetPlayerSpeed();
	// ダメージ計算
	int damage = (int)(playerSpeed);

	m_NowHP -= damage;
}

// 死亡判定
bool HPControl::IsDead()
{
	return m_NowHP <= 0;
}