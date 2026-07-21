#include <d3d11.h>
#include "TimeManager.h"
#include "debug//DebugManager.h"

TimeManager::TimeManager()
	: m_LiWork({0,0})
	, m_Frequency(0)
	, m_OldCount(0)
	, m_NowCount(0)
	, m_MaxDeltaTime(0.05)
	, m_DeltaTime(0.0)
	, m_FpsCounter(0)
	, m_FixedFps(60)
	, m_Fps(0)
	, m_ElapsedTime(0.0)
	, m_IsTimeStop(false)
	, m_IsProcessing(false)
{
	// FPS計測用変数
	m_OldTick = GetTickCount64();	// 現在時間を取得
	m_NowTick = m_OldTick; 

	// 高精度タイマー初期化
	QueryPerformanceFrequency(&m_LiWork);
	m_Frequency = m_LiWork.QuadPart;

	// 時間を取得
	QueryPerformanceCounter(&m_LiWork);
	m_OldCount = m_LiWork.QuadPart;	// 前回計測時の時間
	m_NowCount = m_OldCount;		// 今回計測時の時間

	DebugManager::GetInstance().SetDebugTarget(&m_Fps, "FPS");
	DebugManager::GetInstance().SetDebugTarget(&m_FpsCounter, "FpsCounter");
	DebugManager::GetInstance().SetDebugTarget(&m_DeltaTime, "DeltaTime");
	DebugManager::GetInstance().SetDebugTarget(&m_ElapsedTime, "ElapsedTime");
	DebugManager::GetInstance().SetDebugTarget(&m_IsTimeStop, "TimeStop");
}

// 時間関係処理
void TimeManager::Run()
{
	// ゲームの更新、描画を行わない状態にしておく
	m_IsProcessing = false;

	// 時間を取得
	QueryPerformanceCounter(&m_LiWork);
	m_NowCount = m_LiWork.QuadPart;

	// 今のフレームと前のフレームの時間の差を計算し、デルタタイムに挿入
	const long long COUNT_DIFF = m_NowCount - m_OldCount;
	m_DeltaTime = static_cast<double>(COUNT_DIFF) / static_cast<double>(m_Frequency);

	// デルタタイムが設定した最大更新時間を超えないようにする
	// 一時停止したときやフリーズしたときなど極端に時間が空いた場合、オブジェクトが荒ぶるのを防止
	if (m_DeltaTime > m_MaxDeltaTime)
	{
		m_DeltaTime = m_MaxDeltaTime;
	}

	// 1/m_FixedFps秒経過したかどうか
	if (m_NowCount >= m_OldCount + m_Frequency / m_FixedFps)
	{
		// 時間を経過させる
		m_ElapsedTime += m_DeltaTime;

		// このフレームでゲームの更新、描画を行う
		m_IsProcessing = true;

		m_FpsCounter++;
		m_OldCount = m_NowCount;
	}

	m_NowTick = GetTickCount64();	// 現在時間を取得
	// 1秒経過したかどうか
	if (m_NowTick >= m_OldTick + 1000)
	{
		// この1秒で更新、描画を行った回数をFPSにする
		m_Fps = m_FpsCounter;
		m_FpsCounter = 0;
		m_OldTick = m_NowTick;
	}
}

// 時間を停止させる
void TimeManager::TimeStop(bool IsStop)
{
	m_IsTimeStop = IsStop;
}