#pragma once
#include "EnemyAction.h"

// RandomWalkクラス
// ランダムに歩き回る行動
class RandomWalk : public EnemyAction
{
private:
	float m_Speed;		// 移動速度
	float m_ChangeCnt;	// 方向転換用カウンタ

public:
	RandomWalk() = default; // デフォルトコンストラクタ
	RandomWalk(Transform& targetTransform);

	// 移動速度設定
	void SetSpeed(float speed) { m_Speed = speed; }

	void Update() override;	// 更新
};