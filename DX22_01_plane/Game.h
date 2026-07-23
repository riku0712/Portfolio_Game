#pragma once
#include <iostream>

//
// ゲームクラス
//

// ゲーム全体の初期化、更新、描画、終了を行う。

// 機能
// ・シーンやオブジェクトのようなゲームに関わるすべての初期化、更新、描画、終了を行う。

class Game
{
public:
	Game() = default;
	~Game() = default;

	void Init();			// 初期化
	void Update();			// 更新
	void Draw();			// 描画
	void LateUpdate();		// Update完了後に更新
	void NonStopUpdate();	// 時間停止を受けない更新
	void Uninit();			// 終了
};
