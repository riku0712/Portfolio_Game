#pragma once

// PlayerSpeedManagerクラス
// プレイヤーの速度を管理するクラス
class PlayerSpeedManager
{
public:
	PlayerSpeedManager(const PlayerSpeedManager&) = delete;
	PlayerSpeedManager& operator=(const PlayerSpeedManager&) = delete;
	static PlayerSpeedManager& GetInstance()
	{
		static PlayerSpeedManager instance;
		return instance;
	}

	// プレイヤーの速度を設定
	void SetPlayerSpeed(float speed) { m_PlayerSpeed = speed; }
	// プレイヤーの速度を取得
	float GetPlayerSpeed() const { return m_PlayerSpeed; }

private:
	PlayerSpeedManager() : m_PlayerSpeed(0.0f) {}
	float m_PlayerSpeed; // プレイヤーの現在の速度
};