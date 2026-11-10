#pragma once

// ScoreManagerクラス
// スコア関係の処理を管理する
class ScoreManager
{
public:
	ScoreManager(const ScoreManager&) = delete;
	ScoreManager& operator=(const ScoreManager&) = delete;
	static ScoreManager& GetInstance()
	{
		static ScoreManager instance;
		return instance;
	}

	void AddScore(int score) { m_Score += score; }	// スコア加算
	int GetScore() const { return m_Score; }		// スコア取得
	void ResetScore();	// スコアをリセット

private:
	ScoreManager();
	int m_Score;	// スコア
};