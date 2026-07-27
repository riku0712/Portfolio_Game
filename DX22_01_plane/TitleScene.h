#pragma once
#include "SceneBase.h"
#include "Object.h"

// TitleSceneクラス
class TitleScene : public SceneBase
{
public:
	TitleScene(); // コンストラクタ
	~TitleScene(); // デストラクタ

	void Init() override;			// 初期化
	void Update() override;			// 更新
	void LateUpdate() override {};		// Update完了後に更新
	void NonStopUpdate() override {};	// 時間停止を受けない更新
	void Uninit() override {};			// 終了
};

