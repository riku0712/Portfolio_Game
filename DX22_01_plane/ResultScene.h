#pragma once
#include "SceneBase.h"
#include "Object.h"

// ResultSceneクラス
class ResultScene : public SceneBase
{
private:
	void Init(); // 初期化
	void Uninit(); // 終了処理

public:
	ResultScene(); // コンストラクタ
	~ResultScene(); // デストラクタ

	void Update(); // 更新

	//void SetScore(int c);
};

