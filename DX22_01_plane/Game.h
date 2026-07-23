#pragma once
#include <iostream>
#include <vector>

// 前方宣言
class Object;
class Camera;
class Sound;

class Game
{
public:
	Game(const Game&) = delete;
	Game& operator=(const Game&) = delete;
	static Game& GetInstance()
	{
		static Game instance;
		return instance;
	}

	void Init();	// 初期化
	void Update();	// 更新
	void Draw();	// 描画
	void Uninit();	// 終了処理

private:
	Game();
	~Game();

	int m_Score;
};
