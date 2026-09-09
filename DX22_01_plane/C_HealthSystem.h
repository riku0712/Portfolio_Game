#pragma once
#include <cstdint>
#include "ComponentBase.h"

//
// 体力システムコンポーネント
//

// オブジェクトに体力を持たせるコンポーネント。

// 機能
// ・体力の管理や増減を行う。
// ・体力が上限や下限を超えないように管理する。

class C_HealthSystem : public ComponentInputter<ComponentType::HEALTH_SYSTEM>
{
public:
	explicit C_HealthSystem(Object& owner) : ComponentInputter(owner) {}
	~C_HealthSystem() override {};

	void Init() override {};			// 初期化
	void Update() override {};			// 更新
	void LateUpdate() override {};		// Update完了後に更新
	void NonStopUpdate() override {};	// 時間停止を受けない更新
	void Uninit() override {};			// 終了

	// 体力を設定
	void SetHealth(uint32_t max_health) { m_max_health = max_health; m_now_health = max_health; }

	// 最大体力を取得
	uint32_t GetMaxHealth() const { return m_max_health; }
	// 現在の体力を取得
	uint32_t GetNowHealth() const { return m_now_health; }

	// 現在の体力を増やす（回復）
	void Heal(uint32_t heal);
	// 現在の体力を減らす（ダメージ）
	void Damage(uint32_t damage);

	// 体力が0になっているかどうか
	bool IsDead() { return m_now_health <= 0; }

private:
	uint32_t m_max_health = 1;	// 最大体力
	uint32_t m_now_health = 1;	// 現在の体力
};