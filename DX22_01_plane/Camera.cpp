#include "Renderer.h"
#include "Camera.h"
#include "Window.h"
#include "ObjectContainer.h"
#include "C_Transform.h"
#include "debug//DebugManager.h"

#include "Player.h"
#include "C_Tracking.h"
#include "C_Follow.h"

void Camera::UniqueInit()
{
	AddComponent<C_Transform>();
	AddComponent<C_Tracking>();
	AddComponent<C_Follow>();

	C_Transform* c_transform = GetComponent<C_Transform>();
	Transform transform;
	transform.position = { 0.0f, 0.0f, 0.0f };
	transform.rotation = { 0.0f, 0.0f, 0.0f };
	transform.scale = { 1.0f, 1.0f, 1.0f };
	c_transform->SetTransform(transform);

	C_Tracking* c_tracking = GetComponent<C_Tracking>();
	DirectX::SimpleMath::Vector3 offset = { 0.0f, 2.5f, 0.0f };
	c_tracking->SetOffset(offset);
	c_tracking->Start();

	C_Follow* c_follow = GetComponent<C_Follow>();
	DirectX::SimpleMath::Vector3 distance = { 0.0f, 5.0f, -10.0f };
	c_follow->SetOffset(distance);
	c_follow->SetFollowSpeed(5.0f);
	c_follow->UseTargetRotation(true);
	c_follow->Start();
}

void Camera::UniqueUpdate()
{
	auto t = ObjectContainer::GetInstance().GetObjectByType<Player>(ObjectType::PLAYER);

	C_Tracking* p_tracking = GetComponent<C_Tracking>();
	p_tracking->SetTarget(t[0]->GetID());

	C_Follow* p_follow = GetComponent<C_Follow>();
	p_follow->SetTarget(t[0]->GetID());
}

void Camera::UniqueLateUpdate()
{

}

void Camera::UniqueNonStopUpdate()
{

}

void Camera::UniqueUninit()
{

}

// 描画処理
void Camera::SetCamera(CameraType cameraType)
{
	switch (cameraType)
	{
	case CameraType::_3D:
	{
		DirectX::SimpleMath::Vector3 position = GetComponent<C_Transform>()->GetPosition();
		DirectX::SimpleMath::Vector3 rotation = GetComponent<C_Transform>()->GetRotation();

		// カメラの向きから回転行列を作成
		DirectX::SimpleMath::Matrix rotationMatrix = 
			DirectX::SimpleMath::Matrix::CreateFromYawPitchRoll(rotation.y, rotation.x, rotation.z);

		// カメラの前方向を求める
		DirectX::SimpleMath::Vector3 forward =
			DirectX::SimpleMath::Vector3::Transform(DirectX::SimpleMath::Vector3(0.0f, 0.0f, 1.0f), rotationMatrix);
		// カメラの上方向を求める
		DirectX::SimpleMath::Vector3 up =
			DirectX::SimpleMath::Vector3::Transform(DirectX::SimpleMath::Vector3(0.0f, 1.0f, 0.0f), rotationMatrix);

		// 注視点の座標
		DirectX::SimpleMath::Vector3 FocusPosition = position + forward;

		// ビュー行列を作成し、レンダラーに設定
		DirectX::SimpleMath::Matrix viewMatrix = DirectX::XMMatrixLookAtLH(position, FocusPosition, up);
		Renderer::SetViewMatrix(&viewMatrix);

		// プロジェクション行列の生成
		constexpr float fieldOfView = DirectX::XMConvertToRadians(45.0f);    // 視野角

		float aspectRatio = static_cast<float>(Window::GetInstance().GetWidth()) / static_cast<float>(Window::GetInstance().GetHeight());	// アスペクト比	
		float nearPlane = 1.0f;        // ニアクリップ
		float farPlane = 1000.0f;      // ファークリップ

		// プロジェクション行列の生成
		DirectX::SimpleMath::Matrix projectionMatrix;
		projectionMatrix = DirectX::XMMatrixPerspectiveFovLH(fieldOfView, aspectRatio, nearPlane, farPlane);	//左手系

		Renderer::SetProjectionMatrix(&projectionMatrix);
		break;
	}
	case CameraType::_2D:
	{
		// ビュー変換後列作成
		DirectX::SimpleMath::Vector3 pos = { 0.0f, 0.0f, -10.0f };
		DirectX::SimpleMath::Vector3 tgt = { 0.0f, 0.0f, 1.0f };
		DirectX::SimpleMath::Vector3 up = DirectX::SimpleMath::Vector3(0.0f, 1.0f, 0.0f);
		DirectX::SimpleMath::Matrix viewMatrix = DirectX::XMMatrixLookAtLH(pos, tgt, up);	// 左手系
		Renderer::SetViewMatrix(&viewMatrix);

		float nearPlane = 1.0f;        // ニアクリップ
		float farPlane = 1000.0f;      // ファークリップ

		// プロジェクション行列の生成
		DirectX::SimpleMath::Matrix projectionMatrix;
		projectionMatrix = DirectX::XMMatrixOrthographicLH(static_cast<float>(Window::GetInstance().GetWidth()), static_cast<float>(Window::GetInstance().GetHeight()), nearPlane, farPlane);
		projectionMatrix = DirectX::XMMatrixTranspose(projectionMatrix);
		Renderer::SetProjectionMatrix(&projectionMatrix);
		break;
	}
	default:
		break;
	}
}