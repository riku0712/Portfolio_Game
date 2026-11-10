#pragma once

// HPControlクラス
// HPやダメージ計算を管理するクラス
class HPControl
{
private:
	int m_MaxHP;	// 最大HP
	int m_NowHP;	// 現在のHP
public:
	HPControl(int maxHP);
	void Damage();	// ダメージ
	bool IsDead();	// 死亡判定
};