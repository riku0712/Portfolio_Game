#pragma once
#include <iostream>
#include "SoundData.h"
#include "Singleton.h"

//
// サウンドマネージャー
//

// BGM、SEを管理する。

// 機能
// ・シングルトンの機能を持つ。
// ・Soundクラスの生成・破棄を管理する。
// ・BGMやSEの再生、停止、一時停止を行える。

// 前方宣言
class Sound;

class SoundManager
{
	SINGLETON(SoundManager)
public:
	void Play(SOUND_LABEL label);	// 再生
	void Stop(SOUND_LABEL label);	// 停止
	void Pause(SOUND_LABEL label);	// 一時停止

private:
	SoundManager();
	~SoundManager();

	std::unique_ptr<Sound> m_sound ;
};