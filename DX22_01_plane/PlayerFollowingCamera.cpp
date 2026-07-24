//#include "Renderer.h"
//#include "PlayerFollowingCamera.h"
//#include "Window.h"
//#include "input.h"
//#include "Game.h"
//#include "TimeManager.h"
//
//#include "Player.h"
//#include "Material.h"
//#include "Texture.h"
//
//#include "debug//DebugManager.h"
//#include "ObjectContainer.h"
//
//PlayerFollowingCamera::PlayerFollowingCamera()
//	:m_CameraYaw(0)
//{
//}
//
//PlayerFollowingCamera::~PlayerFollowingCamera()
//{
//}
//
//// 初期化処理
//void PlayerFollowingCamera::Init()
//{
//}
//
//// 更新処理
//void PlayerFollowingCamera::Update()
//{
//	ObjectID test = { 0, 0 };
//	// プレイヤー取得
//	const Player* player = ObjectContainer::GetInstance().GetObjectByID<Player>(test);
//	// プレイヤーが存在するなら
//	if (player)
//	{
//		const float deltaTime = TimeManager::GetInstance().GetDeltaTime();	// デルタタイム
//
//		// ターゲットをプレイヤーに設定し、高さを調整
//		Vector3 playerPos = player->GetPosition();
//		playerPos.y += 3.0f;
//
//		// プレイヤーの振向を取得
//		const float playerYaw = player->GetRotation().y;
//
//		// プレイヤーとカメラの振向の差異
//		float yawDiff = playerYaw - m_CameraYaw;
//
//		// プレイヤーとカメラの振向の差異をゆっくりとなくす
//		constexpr float yawSmoothingSpeed = 6.0f;	// 振向の差異がなくなる速度
//		m_CameraYaw += yawDiff * (1.0f - std::exp(-yawSmoothingSpeed * deltaTime));
//
//		// カメラの向いている方向を計算
//		const Vector3 forward(std::sin(m_CameraYaw), 0.0f, std::cos(m_CameraYaw));
//
//		const Vector3 up = Vector3::Up;		// 上方向を表すベクトル
//		constexpr float distance = -5.0f;	// プレイヤーとカメラの距離
//		constexpr float height = 0.0f;		// プレイヤーとカメラの高さの差
//
//		// 目標位置
//		const Vector3 targetPos = playerPos - forward * distance + up * height;
//
//		// プレイヤーとカメラの距離をゆっくりと短くする
//		constexpr float posSmoothingSpeed = 5.0f;						// 距離が短くなる速度
//		float alpha = 1.0f - std::exp(-posSmoothingSpeed * deltaTime);	// このフレームでプレイヤーにどれだけ寄せるか
//		
//		// 現在のカメラの位置
//		Vector3 nowPos = m_Transform.position;
//
//		// 現在のカメラの位置と目標位置の間をalphaで補完し、カメラの位置を設定
//		Vector3 cameraPos = nowPos + (targetPos - nowPos) * alpha;
//
//		// カメラの位置を設定
//		SetPosition(cameraPos);
//		m_Target = playerPos;
//	}
//}
//
////終了処理
//void PlayerFollowingCamera::Uninit()
//{
//}