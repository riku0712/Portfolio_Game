#include "ScoreManager.h"

ScoreManager::ScoreManager()
	:m_Score(0)
{
}

//スコアをリセット
void ScoreManager::ResetScore()
{
	m_Score = 0;
}