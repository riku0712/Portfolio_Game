#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include "Camera.h"

//
// シーン基礎クラス
//

// シーンを作成するための基底クラス。

// 機能
// ・シーンの初期化、更新、終了処理を定義している。
// ・シーンで唯一のカメラを持つ。

class SceneBase
{
public:
	SceneBase();
	virtual ~SceneBase() = default;

	virtual void Init() = 0;			// 初期化
	virtual void Update() = 0;			// 更新
	virtual void LateUpdate() = 0;		// Update完了後に更新
	virtual void NonStopUpdate() = 0;	// 時間停止を受けない更新
	virtual void Uninit() = 0;			// 終了

	Camera& GetCamera() { return *m_camera; }

protected:
	std::unique_ptr<Camera> m_camera;	// カメラ
};