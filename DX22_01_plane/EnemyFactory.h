#pragma once
#include "EnemyBreed.h"
#include <unordered_map>

// EnemyFactoryクラス
// 各エネミーを生成するクラス
class EnemyFactory
{
public:
	EnemyFactory(const EnemyFactory&) = delete;
	EnemyFactory& operator=(const EnemyFactory&) = delete;
	static EnemyFactory& GetInstance()
	{
		static EnemyFactory instance;
		return instance;
	}

	// 読み込み
	void Load();

	const EnemyBreed& GetEnemyBreed(const std::string& name) {return m_EnemyTable.at(name); }


private:
	EnemyFactory() = default;
	~EnemyFactory() = default;

	// 生成済みエネミーのキャッシュ
	std::unordered_map<std::string, EnemyBreed> m_EnemyTable;
};