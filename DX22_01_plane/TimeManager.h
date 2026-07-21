#pragma once
// TimeManagerクラス
// 時間関係の処理を管理する
class TimeManager
{
public:
	TimeManager(const TimeManager&) = delete;
	TimeManager& operator=(const TimeManager&) = delete;
	static TimeManager& GetInstance()
	{
		static TimeManager instance;
		return instance;
	}

	void Run();	// 時間関係処理
	void TimeStop(bool IsStop);	// 時間を停止させる
	// 時間が停止しているかどうか
	bool IsTimeStop() const { return m_IsTimeStop; }

	double GetDeltaTime() const { return m_DeltaTime; }		// デルタタイム取得
	int GetFPS() const { return m_Fps; }					// FPS取得
	double GetElapsedTime() const { return m_ElapsedTime; }	// 経過時間取得
	bool GetIsProcessing() const { return m_IsProcessing; }

private:
	TimeManager();

	LARGE_INTEGER m_LiWork;
	long long m_Frequency;	// どれくらい細かく時間をカウントするか
	long long m_OldCount;	// 前のフレームの時間
	long long m_NowCount;	// 今のフレームの時間

	// デルタタイムの最大更新時間
	// どれだけ遅れてもここで設定された秒数分しか更新しない
	const double m_MaxDeltaTime;
	// デルタタイム(前のフレームから今のフレームまでの経過時間（秒）)
	double m_DeltaTime;

	// FPS測定用変数
	int m_FpsCounter;
	UINT64 m_OldTick;	// 前回計測時の時間
	UINT64 m_NowTick;	// 今回計測時の時間

	// FPSの固定値
	const int m_FixedFps;
	// 現在のFPS
	int m_Fps;

	// ゲームを開始してからの経過時間
	double m_ElapsedTime;	

	// 時間を停止させるかどうか
	bool m_IsTimeStop;
	// ゲームの処理を行うかどうか
	bool m_IsProcessing;
};