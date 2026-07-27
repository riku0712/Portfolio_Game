#pragma once
#include "Scene.h"
#include "Object.h"

// TitleSceneクラス
class TitleScene : public Scene
{
public:
	TitleScene(); // コンストラクタ
	~TitleScene(); // デストラクタ

	void Update(); // 更新
	void Init(); // 初期化
	//void Uninit(); // 終了処理
};

