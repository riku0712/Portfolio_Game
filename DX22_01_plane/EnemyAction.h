#pragma once
#include "Transform.h"

// EnemyActionクラス
// エネミーの行動を管理する基底クラス
class EnemyAction
{
private:
	Transform& m_TargetTransform;	// 対象のトランスフォーム

protected:
	// 位置取得
	DirectX::SimpleMath::Vector3 GetTargetPosition() const { return m_TargetTransform.pos; }
	// 位置入力
	void SetTargetPosition(DirectX::SimpleMath::Vector3 pos) { m_TargetTransform.pos = pos; }

	// 回転取得
	DirectX::SimpleMath::Vector3 GetTargetRotation() const { return m_TargetTransform.rot; }
	// 回転入力
	void SetTargetRotation(DirectX::SimpleMath::Vector3 rot) { m_TargetTransform.rot = rot; }

	// 大きさ取得
	DirectX::SimpleMath::Vector3 GetTargetScale() const { return m_TargetTransform.sca; }
	// 大きさ入力
	void SetTargetScale(DirectX::SimpleMath::Vector3 sca) { m_TargetTransform.sca = sca; }

public:
	EnemyAction(Transform& targetTransform);
	virtual ~EnemyAction() {}; // 仮想デストラクタ

	virtual void Update() = 0;	// 更新
};