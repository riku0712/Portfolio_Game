#pragma once
#include <iostream>
#include <optional>
#include "Singleton.h"

//
// シーンマネージャー
//

// ゲーム全体のシーンを管理する。

// 機能
// ・シングルトンの機能を持つ。
// ・現在のシーンを管理する。
// ・シーン遷移を管理する。
// ・シーンの更新を行う。
// ・現在のシーンのカメラを取得できる。（現状）

// 前方宣言
class SceneBase;
class Camera;

// シーン名称
enum class SceneName
{
	TITLE,
	STAGE_SELECT,
	GAME,
	RESULT
};

class SceneManager
{
	SINGLETON(SceneManager)
public:
	void NextScene(SceneName name);	// シーン遷移を予約

	void Init();			// 初期化
	void Update();			// 更新
	void LateUpdate();		// Update完了後に更新
	void NonStopUpdate();	// 時間停止を受けない更新

	Camera& GetCamera();	// カメラ取得
	const Camera& GetCamera() const;	// カメラ取得

private:
	SceneManager();
	~SceneManager();

	void LoadScene();	// シーン遷移

	std::unique_ptr<SceneBase> m_current_scene;	// 現在のシーン
	std::optional<SceneName> m_next_scene;		// 予約されたシーン
};