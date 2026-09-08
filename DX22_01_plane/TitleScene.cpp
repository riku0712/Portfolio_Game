#include "TitleScene.h"
#include "Input.h"
#include "NoopCamera.h"
#include "SceneManager.h"
#include "ObjectContainer.h"
#include "TestObject.h"
#include "TestObject2.h"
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
	SoundManager::GetInstance().Play(STAGE_BGM);

	// カメラを設定
	m_Cameras.emplace_back(std::make_unique<NoopCamera>());

	ObjectContainer::GetInstance().AddObject<TestObject>();
	ObjectContainer::GetInstance().AddObject<TestObject2>();

	//// スコアをリセット
	//ScoreManager::GetInstance().ResetScore();

	//ObjectID id1 = ObjectContainer::GetInstance().AddObject<Texture2D>();
	//Texture2D* pt1(ObjectContainer::GetInstance().GetObjectByID<Texture2D>(id1));
	//pt1->SetTexture("assets/texture/pipo-bg003.jpg");
	//pt1->SetPosition(0.0f, 0.0f, 0.0f);
	//pt1->SetRotation(0.0f, 0.0f, 0.0f);
	//pt1->SetScale(1280.0f, 720.0f, 0.0f);

	//ObjectID id2 = ObjectContainer::GetInstance().AddObject<Texture2D>();
	//Texture2D* pt2(ObjectContainer::GetInstance().GetObjectByID<Texture2D>(id2));
	//pt2->SetTexture("assets/texture/Text.png");
	//pt2->SetPosition(370.0f, -320.0f, 0.0f);
	//pt2->SetRotation(0.0f, 0.0f, 0.0f);
	//pt2->SetScale(500.0f, 80.0f, 0.0f);

	//ObjectID id3 = ObjectContainer::GetInstance().AddObject<Texture2D>();
	//Texture2D* pt3(ObjectContainer::GetInstance().GetObjectByID<Texture2D>(id3));
	//pt3->SetTexture("assets/texture/TitleLogo.png");
	//pt3->SetPosition(0.0f, 100.0f, 0.0f);
	//pt3->SetRotation(0.0f, 0.0f, 0.0f);
	//pt3->SetScale(900.0f, 500.0f, 0.0f);

	//ObjectID id4 = ObjectContainer::GetInstance().AddObject<Texture2D>();
	//Texture2D* pt4(ObjectContainer::GetInstance().GetObjectByID<Texture2D>(id4));
	//pt4->SetTexture("assets/texture/SpaceKey.png");
	//pt4->SetPosition(0.0f, -200.0f, 0.0f);
	//pt4->SetRotation(0.0f, 0.0f, 0.0f);
	//pt4->SetScale(400.0f, 100.0f, 0.0f);
}

// 更新
void TitleScene::Update()
{
	// スペースキーを押してステージへ
	if (Input::GetInstance().GetKeyTrigger(VK_SPACE))
	{
		SceneManager::GetInstance().NextScene(SceneName::GAME);
	}
}
