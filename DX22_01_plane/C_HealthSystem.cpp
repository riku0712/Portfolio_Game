#include "C_HealthSystem.h"

// 現在の体力を増やす（回復）
void C_HealthSystem::Heal(__int32 heal)
{
	// 現在の体力が最大体力を上回らないようにする
	if (m_now_health + heal < m_max_health)
	{
		m_now_health += heal;
	}
}

// 現在の体力を減らす（ダメージ）
void C_HealthSystem::Damage(__int32 damage)
{
	// 現在の体力が0を下回らないようにする
	if (m_now_health != 0)
	{
		m_now_health -= damage;
		if (0 > m_now_health)
		{
			m_now_health = 0;
		}
	}
}