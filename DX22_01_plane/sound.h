#pragma once
#include <xaudio2.h>

// サウンドファイル
typedef enum
{
	STAGE_BGM = 0,		// ステージBGM
	HIT_SOUND = 1,			// ヒット音
	ENGINE_SOUND = 2,		// エンジン音
	ENGINE_SOUND_2 = 3,		// エンジン音2
	STOP_SOUND = 4,			// ストップ音
	DEAD_SOUND = 5,			// 死亡音
	HIGHSPEED_BGM = 6,		// ハイスピードBGM

	SOUND_LABEL_MAX,
} SOUND_LABEL;

class Sound {
private:
	// パラメータ構造体
	typedef struct
	{
		LPCSTR filename;	// 音声ファイルまでのパスを設定
		bool bLoop;			// trueでループ。通常BGMはture、SEはfalse。
	} PARAM;

	PARAM m_param[SOUND_LABEL_MAX] =
	{
		{"assets/BGM/maou_bgm_neorock83.wav", true},
		{"assets/sound/Hit-Punch08-1(High).wav", false},
		{"assets/sound/SNES-Racing02-02(Engine_Loop).wav", true},
		{"assets/sound/SNES-Racing02-02(Engine_Loop)2.wav", true},
		{"assets/sound/SNES-Racing02-08(Slip).wav", false},
		{"assets/sound/Samurai_shout1b.wav", false},
		{"assets/BGM/maou_bgm_neorock83_2.wav", true},
	};

	IXAudio2* m_pXAudio2 = NULL;
	IXAudio2MasteringVoice* m_pMasteringVoice = NULL;
	IXAudio2SourceVoice* m_pSourceVoice[SOUND_LABEL_MAX];
	WAVEFORMATEXTENSIBLE m_wfx[SOUND_LABEL_MAX]; // WAVフォーマット
	XAUDIO2_BUFFER m_buffer[SOUND_LABEL_MAX];
	BYTE* m_DataBuffer[SOUND_LABEL_MAX];

	HRESULT FindChunk(HANDLE, DWORD, DWORD&, DWORD&);
	HRESULT ReadChunkData(HANDLE, void*, DWORD, DWORD);

public:
	// ゲームループ開始前に呼び出すサウンドの初期化処理
	HRESULT Init(void);

	// ゲームループ終了後に呼び出すサウンドの解放処理
	void Uninit(void);

	// 引数で指定したサウンドを再生する
	void Play(SOUND_LABEL label);

	// 引数で指定したサウンドを停止する
	void Stop(SOUND_LABEL label);

	// 引数で指定したサウンドの再生を再開する
	void Resume(SOUND_LABEL label);

};