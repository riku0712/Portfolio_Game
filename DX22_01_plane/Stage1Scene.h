#pragma once
#include "SceneBase.h"
#include "Object.h"

// Stage1Scenクラス
class Stage1Scene : public SceneBase
{
private:
	double m_TimeCnt;	// 制限時間用カウンタ
	double m_SpawnCnt;	// エネミー生成用カウンタ

	void Init(); // 初期化
	void Uninit(); // 終了処理

	ObjectID m_playerID;				// プレイヤーのID
	std::vector<ObjectID> m_enemyIDs;	// 敵のID群

public:
	Stage1Scene(); // コンストラクタ
	~Stage1Scene(); // デストラクタ

	void Update(); // 更新
};

