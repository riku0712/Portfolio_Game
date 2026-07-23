#include "SoundManager.h"
#include "sound.h"

SoundManager::SoundManager()
{
	m_sound = std::make_unique<Sound>();
	m_sound.get()->Init();
}
SoundManager::~SoundManager()
{
	m_sound.get()->Uninit();
}

// 再生
void SoundManager::Play(SOUND_LABEL label)
{
	m_sound.get()->Play(label);
}
// 停止
void SoundManager::Stop(SOUND_LABEL label)
{
	m_sound.get()->Stop(label);
}
// 一時停止
void SoundManager::Pause(SOUND_LABEL label)
{
	m_sound.get()->Resume(label);
}