#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include "sound.h"
#include "ObjectContainer.h"
#include "Camera.h"

// 前方宣言
class Object;

//Scene クラス
class Scene
{
public:
	Scene(); // コンストラクタ
	virtual ~Scene(); // デストラクタ(virtualが必要)
	virtual void Update() = 0; // 更新（純粋仮想関数）
	virtual void Init() = 0;
	Camera* GetCamera() { return m_Cameras[0].get(); }

protected:
	std::vector<std::unique_ptr<Camera>> m_Cameras;	// カメラ群
};
