#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include "ObjectContainer.h"
#include "Camera.h"

//
// シーン基礎クラス
//

// シーンを作成するための基底クラス。

// 機能
// ・

//Scene クラス
class SceneBase
{
public:
	SceneBase() = default;
	virtual ~SceneBase() { m_Cameras.clear(); }

	virtual void Init() = 0;			// 初期化
	virtual void Update() = 0;			// 更新
	virtual void LateUpdate() = 0;		// Update完了後に更新
	virtual void NonStopUpdate() = 0;	// 時間停止を受けない更新
	virtual void Uninit() = 0;			// 終了

	Camera* GetCamera() { return m_Cameras[0].get(); }

protected:
	std::vector<std::unique_ptr<Camera>> m_Cameras;	// カメラ群
};
