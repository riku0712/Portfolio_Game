//#include "ResultScene.h"
//#include "Game.h"
//#include "Input.h"
//#include "Texture2D.h"
//#include "ScoreManager.h"
//#include "SoundManager.h"
//#include "NoopCamera.h"
//#include "SceneManager.h"
//
//// コンストラクタ
//ResultScene::ResultScene()
//{
//	Init();
//}
//
//// デストラクタ
//ResultScene::~ResultScene()
//{
//	Uninit();
//}
//
//// 初期化
//void ResultScene::Init()
//{
//	// カメラを設定
//	m_Cameras.emplace_back(std::make_unique<NoopCamera>());
//
//	SoundManager::GetInstance().Stop(STAGE_BGM);
//	SoundManager::GetInstance().Stop(HIT_SOUND);
//	SoundManager::GetInstance().Stop(ENGINE_SOUND);
//	SoundManager::GetInstance().Stop(ENGINE_SOUND_2);
//	SoundManager::GetInstance().Stop(STOP_SOUND);
//	SoundManager::GetInstance().Stop(DEAD_SOUND);
//	SoundManager::GetInstance().Stop(HIGHSPEED_BGM);
//
//	ObjectID id1 = ObjectContainer::GetInstance().AddObject<Texture2D>();
//	Texture2D* pt1 = ObjectContainer::GetInstance().GetObjectByID<Texture2D>(id1);
//	pt1->SetTexture("assets/texture/pipo-bg003.jpg");
//	pt1->SetScale(1280.0f, 720.0f, 0.0f);
//
//	ObjectID id2 = ObjectContainer::GetInstance().AddObject<Texture2D>();
//	Texture2D* pt2 = ObjectContainer::GetInstance().GetObjectByID<Texture2D>(id2);
//	pt2->SetTexture("assets/texture/mes01_f01_d02_c03_02.png");
//	pt2->SetPosition(75.0f, -100.0f, 0.0f);
//	pt2->SetScale(150.0f, 150.0f, 0.0f);
//	pt2->SetUV(1,1,10,2);
//
//	ObjectID id3 = ObjectContainer::GetInstance().AddObject<Texture2D>();
//	Texture2D* pt3 = ObjectContainer::GetInstance().GetObjectByID<Texture2D>(id3);
//	pt3->SetTexture("assets/texture/mes01_f01_d02_c03_02.png");
//	pt3->SetPosition(-75.0f, -100.0f, 0.0f);
//	pt3->SetScale(150.0f, 150.0f, 0.0f);
//	pt3->SetUV(1, 1, 10, 2);
//
//	ObjectID id4 = ObjectContainer::GetInstance().AddObject<Texture2D>();
//	Texture2D* pt4 = ObjectContainer::GetInstance().GetObjectByID<Texture2D>(id4);
//	pt4->SetTexture("assets/texture/mes01_f01_d01_c03_06.png");
//	pt4->SetPosition(0.0f, 100.0f, 0.0f);
//	pt4->SetScale(600.0f, 200.0f, 0.0f);
//	pt4->SetUV(1, 1, 1, 1);
//
//	ObjectID id5 = ObjectContainer::GetInstance().AddObject<Texture2D>();
//	Texture2D* pt5(ObjectContainer::GetInstance().GetObjectByID<Texture2D>(id5));
//	pt5->SetTexture("assets/texture/SpaceKey.png");
//	pt5->SetPosition(0.0f, -200.0f, 0.0f);
//	pt5->SetRotation(0.0f, 0.0f, 0.0f);
//	pt5->SetScale(400.0f, 100.0f, 0.0f);
//
//	// スコアマネージャーからスコアを取得
//	int score = ScoreManager::GetInstance().GetScore();
//	// スコア表示
//	int num = score % 10;
//	pt2->SetUV(num + 1, 1, 10, 2);
//	score /= 10;
//
//	num = score % 10;
//	pt3->SetUV(num + 1, 1, 10, 2);
//}
//
//// 更新
//void ResultScene::Update()
//{
//	// スペースキーを押してタイトルへ
//	if (Input::GetInstance().GetKeyTrigger(VK_SPACE))
//	{
//		SceneManager::GetInstance().NextScene(SceneName::TITLE);
//	}
//}
//
//// 終了処理
//void ResultScene::Uninit()
//{
//}
//
////void ResultScene::SetScore(int c)
////{
////	Texture2D* stringObj = dynamic_cast<Texture2D*>(m_MySceneObjects[1]);
////	switch (c)
////	{
////	case -4:
////		stringObj->SetUV(1, 2, 1, 13);
////		break;
////	case -3:
////		stringObj->SetUV(1, 3, 1, 13);
////		break;
////	case -2:
////		stringObj->SetUV(1, 4, 1, 13);
////		break;
////	case -1:
////		stringObj->SetUV(1, 5, 1, 13);
////		break;
////	case 0:
////		stringObj->SetUV(1, 6, 1, 13);
////		break;
////	case 1:
////		stringObj->SetUV(1, 7, 1, 13);
////		break;
////	case 2:
////		stringObj->SetUV(1, 8, 1, 13);
////		break;
////	case 3:
////		stringObj->SetUV(1, 9, 1, 13);
////		break;
////	case 4:
////		stringObj->SetUV(1, 10, 1, 13);
////		break;
////	case 5:
////		stringObj->SetUV(1, 11, 1, 13);
////		break;
////	case 6:
////		stringObj->SetUV(1, 12, 1, 13);
////		break;
////	default:
////		stringObj->SetUV(1, 12, 1, 13);
////		break;
////	}
////}
