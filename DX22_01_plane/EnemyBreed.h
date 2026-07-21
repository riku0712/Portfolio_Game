#pragma once
#include "RenderAssetsManager.h"

// EnemyBreedクラス
// エネミーの種類を表すクラス
class EnemyBreed
{
private:
	std::string m_Name;			// 名前
	std::string m_AssetsName;	// 使用するアセットの名前
	int m_MaxHP;				// 最大HP
	float m_Speed;				// 移動速度

public:
	EnemyBreed(std::string name, std::string assetsName, int maxHP, float speed)
		: m_Name(name)
		, m_AssetsName(assetsName)
		, m_MaxHP(maxHP)
		, m_Speed(speed)
	{}

	// 名前取得
	std::string GetName() const { return m_Name; }
	// 使用するアセットの名前取得
	std::string GetAssetsName() const { return m_AssetsName; }
	// 最大HP取得
	int GetMaxHP() const { return m_MaxHP; }
	// 速度取得
	float GetSpeed() const { return m_Speed; }
};