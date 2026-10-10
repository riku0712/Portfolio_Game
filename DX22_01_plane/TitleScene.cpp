#include "TitleScene.h"
#include "Input.h"
#include "NoopCamera.h"
#include "SceneManager.h"
#include "ObjectContainer.h"
#include "Floor.h"
#include "Player.h"
#include "SoundManager.h"

TitleScene::TitleScene()
{
}
TitleScene::~TitleScene()
{
}

// 初期化
void TitleScene::Init()
{
	//SoundManager::GetInstance().Play(STAGE_BGM);
	ObjectContainer::GetInstance().AddObject<Floor>();
	ObjectContainer::GetInstance().AddObject<Player>();

}

// 更新
void TitleScene::Update()
{
	//// スペースキーを押してステージへ
	//if (Input::GetInstance().GetKeyTrigger(VK_SPACE))
	//{
	//	SceneManager::GetInstance().NextScene(SceneName::GAME);
	//}
}
